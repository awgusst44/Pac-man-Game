/**
 * @file    test_enums.cpp
 * @brief   Teste unitare pentru enum-uri și funcțiile lor (biblioteca pacman_enums).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <array>
#include <sstream>

#include "Enums.hpp"
#include "TestFramework.hpp"

using namespace pacman;

TEST(Enums, OppositeSwapsDirections) {
    CHECK_EQ(opposite(Direction::Up), Direction::Down);
    CHECK_EQ(opposite(Direction::Down), Direction::Up);
    CHECK_EQ(opposite(Direction::Left), Direction::Right);
    CHECK_EQ(opposite(Direction::Right), Direction::Left);
    CHECK_EQ(opposite(Direction::None), Direction::None);
}

TEST(Enums, OppositeOfOppositeIsOriginal) {
    const std::array<Direction, 5> all{{Direction::None, Direction::Up, Direction::Down,
                                         Direction::Left, Direction::Right}};
    for (Direction dir : all) {
        CHECK_EQ(opposite(opposite(dir)), dir);
    }
}

TEST(Enums, DirectionFromCommand) {
    CHECK_EQ(directionFromCommand(Command::MoveUp), Direction::Up);
    CHECK_EQ(directionFromCommand(Command::MoveDown), Direction::Down);
    CHECK_EQ(directionFromCommand(Command::MoveLeft), Direction::Left);
    CHECK_EQ(directionFromCommand(Command::MoveRight), Direction::Right);
    CHECK_EQ(directionFromCommand(Command::Pause), Direction::None);
    CHECK_EQ(directionFromCommand(Command::Quit), Direction::None);
    CHECK_EQ(directionFromCommand(Command::None), Direction::None);
}

TEST(Enums, ToStringReturnsStdString) {
    const std::string left = toString(Direction::Left);  // std::string, nu char*
    CHECK_EQ(left, std::string("Left"));
    CHECK_EQ(toString(Direction::None), std::string("None"));
    CHECK_EQ(toString(GameState::Running), std::string("Running"));
    CHECK_EQ(toString(GameState::Won), std::string("Won"));
    CHECK_EQ(toString(GhostType::Blinky), std::string("Blinky"));
    CHECK_EQ(toString(GhostType::Clyde), std::string("Clyde"));
    CHECK_EQ(toString(GhostMode::Frightened), std::string("Frightened"));
    CHECK_EQ(toString(GhostMode::Eaten), std::string("Eaten"));
}

TEST(Enums, ToStringNamesAreDistinct) {
    const std::array<GhostMode, 4> modes{
        {GhostMode::Chase, GhostMode::Scatter, GhostMode::Frightened, GhostMode::Eaten}};
    for (std::size_t i = 0; i < modes.size(); ++i) {
        for (std::size_t j = i + 1; j < modes.size(); ++j) {
            CHECK_NE(toString(modes[i]), toString(modes[j]));
        }
    }
}

TEST(Enums, CellTypeCharRoundTrip) {
    const std::array<CellType, 5> cells{{CellType::Empty, CellType::Wall, CellType::Dot,
                                         CellType::PowerPellet, CellType::GhostHouse}};
    for (CellType cell : cells) {
        CellType parsed = CellType::Wall;
        CHECK(cellFromChar(toChar(cell), parsed));
        CHECK_EQ(parsed, cell);
    }
}

TEST(Enums, CellSymbols) {
    CHECK_EQ(toChar(CellType::Wall), '#');
    CHECK_EQ(toChar(CellType::Dot), '.');
    CHECK_EQ(toChar(CellType::PowerPellet), 'o');
    CHECK_EQ(toChar(CellType::GhostHouse), '-');
    CHECK_EQ(toChar(CellType::Empty), ' ');
}

TEST(Enums, UnknownCellSymbolIsRejected) {
    CellType cell = CellType::Dot;
    CHECK(!cellFromChar('x', cell));
    CHECK(!cellFromChar('P', cell));  // 'P' și 'G' sunt simboluri de nivel, nu de celulă
    CHECK_EQ(cell, CellType::Dot);    // neschimbat
}

TEST(Enums, StreamOutput) {
    std::ostringstream out;
    out << Direction::Left << ' ' << GhostType::Inky << ' ' << GhostMode::Frightened << ' '
        << GameState::Won << ' ' << CellType::PowerPellet;
    CHECK_EQ(out.str(), std::string("Left Inky Frightened Won o"));
}

TEST(Enums, StreamInput) {
    std::istringstream in("Down Clyde Eaten");
    Direction dir = Direction::None;
    GhostType type = GhostType::Blinky;
    GhostMode mode = GhostMode::Chase;
    in >> dir >> type >> mode;
    CHECK(static_cast<bool>(in));
    CHECK_EQ(dir, Direction::Down);
    CHECK_EQ(type, GhostType::Clyde);
    CHECK_EQ(mode, GhostMode::Eaten);
}

TEST(Enums, StreamInputRejectsUnknownNames) {
    std::istringstream badDirection("Sideways");
    Direction dir = Direction::Up;
    badDirection >> dir;
    CHECK(!badDirection);
    CHECK_EQ(dir, Direction::Up);  // neschimbat

    std::istringstream badType("Casper");
    GhostType type = GhostType::Pinky;
    badType >> type;
    CHECK(!badType);
    CHECK_EQ(type, GhostType::Pinky);

    std::istringstream empty("");
    GhostMode mode = GhostMode::Scatter;
    empty >> mode;
    CHECK(!empty);
    CHECK_EQ(mode, GhostMode::Scatter);
}
