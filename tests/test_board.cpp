/**
 * @file    test_board.cpp
 * @brief   Teste unitare pentru clasa Board (biblioteca pacman_board).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <algorithm>
#include <iterator>
#include <set>
#include <sstream>

#include "Board.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;

namespace {

/// Construiește o grilă dintr-un șablon text (aceleași simboluri ca în `toChar`).
Board fromRows(const std::vector<std::string>& rows) {
    Board board(static_cast<int>(rows.front().size()), static_cast<int>(rows.size()));
    for (int y = 0; y < board.height; ++y) {
        for (int x = 0; x < board.width; ++x) {
            cellFromChar(rows[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)], board.at(x, y));
        }
    }
    return board;
}

}  // namespace

TEST(Board, DefaultConstructorIsEmpty) {
    const Board b;
    CHECK_EQ(b.width, 0);
    CHECK_EQ(b.height, 0);
    CHECK(b.cells.empty());
}

TEST(Board, ParameterConstructorFillsAllCells) {
    const Board b(4, 3, CellType::Dot);
    CHECK_EQ(b.width, 4);
    CHECK_EQ(b.height, 3);
    CHECK_EQ(b.cells.size(), 12);
    CHECK_EQ(b.count(CellType::Dot), 12);
}

TEST(Board, ParameterConstructorDefaultFillIsEmpty) {
    const Board b(2, 2);
    CHECK_EQ(b.count(CellType::Empty), 4);
}

TEST(Board, NegativeSizesBecomeZero) {
    CHECK(Board(-2, 5).cells.empty());
    CHECK_EQ(Board(-2, 5).width, 0);
    CHECK(Board(3, -1).cells.empty());
}

TEST(Board, CopyConstructorIsDeep) {
    Board original(3, 3, CellType::Dot);
    Board copy(original);
    CHECK(copy == original);
    copy.at(0, 0) = CellType::Wall;
    CHECK_EQ(original.at(0, 0), CellType::Dot);  // originalul nu se schimbă
    CHECK(copy != original);
}

TEST(Board, AssignmentIsDeep) {
    Board a(3, 3, CellType::Dot);
    Board b;
    b = a;
    b.at(1, 1) = CellType::Wall;
    CHECK_EQ(a.at(1, 1), CellType::Dot);
    CHECK_EQ(b.cells.size(), 9);
}

TEST(Board, SelfAssignmentIsSafe) {
    Board b(3, 3, CellType::Dot);
    Board& alias = b;
    b = alias;
    CHECK_EQ(b.cells.size(), 9);
    CHECK_EQ(b.count(CellType::Dot), 9);
}

TEST(Board, AssignmentChangesDimensions) {
    Board big(5, 5, CellType::Wall);
    Board small(1, 2, CellType::Dot);
    big = small;
    CHECK_EQ(big.width, 1);
    CHECK_EQ(big.height, 2);
    CHECK(big == small);
}

TEST(Board, EqualityComparesSizeAndCells) {
    Board a(2, 2);
    Board b(2, 2);
    CHECK(a == b);
    b.at(1, 1) = CellType::Dot;
    CHECK(a != b);
    CHECK(Board(2, 3) != Board(3, 2));  // același număr de celule, alte dimensiuni
}

TEST(Board, InBounds) {
    const Board b(3, 2);
    CHECK(b.inBounds(0, 0));
    CHECK(b.inBounds(2, 1));
    CHECK(!b.inBounds(3, 0));
    CHECK(!b.inBounds(0, 2));
    CHECK(!b.inBounds(-1, 0));
    CHECK(!b.inBounds(0, -1));
}

TEST(Board, AtReadsAndWrites) {
    Board b(3, 2);
    b.at(2, 1) = CellType::PowerPellet;
    CHECK_EQ(b.at(2, 1), CellType::PowerPellet);
    CHECK_EQ(b.cells[5], CellType::PowerPellet);  // index = y * width + x
}

TEST(Board, GetOutsideIsWall) {
    const Board b(2, 2, CellType::Dot);
    CHECK_EQ(b.get(0, 0), CellType::Dot);
    CHECK_EQ(b.get(-1, 0), CellType::Wall);
    CHECK_EQ(b.get(0, 5), CellType::Wall);
}

TEST(Board, WrapImplementsTunnel) {
    const Board b(5, 3);
    CHECK(b.wrap(Position(-1, 0)) == Position(4, 0));
    CHECK(b.wrap(Position(5, 0)) == Position(0, 0));
    CHECK(b.wrap(Position(2, -1)) == Position(2, 2));
    CHECK(b.wrap(Position(2, 3)) == Position(2, 0));
    CHECK(b.wrap(Position(2, 1)) == Position(2, 1));  // în interior nu se schimbă
}

TEST(Board, WrapOnEmptyBoardKeepsPosition) {
    const Board b;
    CHECK(b.wrap(Position(3, 4)) == Position(3, 4));
}

TEST(Board, IsWalkable) {
    Board b(3, 1);
    b.at(0, 0) = CellType::Empty;
    b.at(1, 0) = CellType::Wall;
    b.at(2, 0) = CellType::GhostHouse;
    CHECK(b.isWalkable(Position(0, 0), false));
    CHECK(!b.isWalkable(Position(1, 0), false));
    CHECK(!b.isWalkable(Position(1, 0), true));    // peretele nu se trece niciodată
    CHECK(!b.isWalkable(Position(2, 0), false));   // casa fantomelor: doar pentru fantome
    CHECK(b.isWalkable(Position(2, 0), true));
    CHECK(!b.isWalkable(Position(3, 0), true));    // în afara grilei
}

TEST(Board, CountAndPositionsOf) {
    const Board b = fromRows({"#.o", ".#.", "..."});
    CHECK_EQ(b.count(CellType::Wall), 2);
    CHECK_EQ(b.count(CellType::Dot), 6);
    CHECK_EQ(b.count(CellType::PowerPellet), 1);

    const std::set<Position> walls = b.positionsOf(CellType::Wall);
    CHECK_EQ(walls.size(), 2);
    CHECK(walls.count(Position(0, 0)) == 1);
    CHECK(walls.count(Position(1, 1)) == 1);
    CHECK(b.positionsOf(CellType::GhostHouse).empty());
}

TEST(Board, ReachableFromCoversConnectedCells) {
    const Board b = fromRows({"#####",
                              "#...#",
                              "#####"});
    const std::set<Position> reached = b.reachableFrom(Position(1, 1));
    CHECK_EQ(reached.size(), 3);
    CHECK(reached.count(Position(3, 1)) == 1);
}

TEST(Board, ReachableFromStopsAtWalls) {
    const Board b = fromRows({"#####",
                              "#.#.#",
                              "#####"});
    const std::set<Position> reached = b.reachableFrom(Position(1, 1));
    CHECK_EQ(reached.size(), 1);
    CHECK(reached.count(Position(3, 1)) == 0);
}

TEST(Board, ReachableFromUsesTunnel) {
    const Board b = fromRows({"#####",
                              " ... ",
                              "#####"});
    const std::set<Position> reached = b.reachableFrom(Position(2, 1));
    CHECK_EQ(reached.size(), 5);  // cele două capete sunt legate prin tunel
    const Board narrow = fromRows({"#####",
                                   " .#. ",
                                   "#####"});
    // din (1,1) se ajunge la (0,1) și, prin tunel, la (4,1) și (3,1)
    CHECK(narrow.reachableFrom(Position(1, 1)).count(Position(3, 1)) == 1);
}

TEST(Board, ReachableFromAvoidsGhostHouse) {
    const Board b = fromRows({"#####",
                              "#.-.#",
                              "#####"});
    const std::set<Position> reached = b.reachableFrom(Position(1, 1));
    CHECK_EQ(reached.size(), 1);  // casa fantomelor blochează drumul
}

TEST(Board, ReachableFromInvalidStartIsEmpty) {
    const Board b = fromRows({"#.#"});
    CHECK(b.reachableFrom(Position(0, 0)).empty());   // perete
    CHECK(b.reachableFrom(Position(9, 9)).empty());   // în afara grilei
}

TEST(Board, StreamOutputFormat) {
    Board b(5, 3, CellType::Dot);
    b.at(0, 0) = CellType::Wall;
    b.at(2, 1) = CellType::PowerPellet;
    b.at(3, 1) = CellType::GhostHouse;
    b.at(4, 2) = CellType::Empty;
    std::ostringstream out;
    out << b;
    CHECK_EQ(out.str(), std::string("Board 5x3\n#....\n..o-.\n.... \n"));
}

TEST(Board, StreamRoundTrip) {
    Board b(5, 3, CellType::Dot);
    b.at(0, 0) = CellType::Wall;
    b.at(2, 1) = CellType::PowerPellet;
    b.at(4, 2) = CellType::Empty;
    CHECK(testsupport::roundTrip(b));
}

TEST(Board, StreamInputAcceptsWindowsLineEndings) {
    std::istringstream in("Board 3x2\r\n#.#\r\n o-\r\n");
    Board b;
    in >> b;
    REQUIRE(static_cast<bool>(in));
    CHECK_EQ(b.at(0, 1), CellType::Empty);
    CHECK_EQ(b.at(1, 1), CellType::PowerPellet);
    CHECK_EQ(b.at(2, 1), CellType::GhostHouse);
}

TEST(Board, StreamInputRejectsBadFormatAndKeepsObject) {
    const char* badInputs[] = {
        "Board 3x2\n#.#\n#x#\n",   // simbol necunoscut
        "Board 3x2\n#.#\n",        // rând lipsă
        "Board 3x2\n#.#\n#.\n",    // rând prea scurt
        "Board 5000x5000\n",       // dimensiune absurdă
        "Board -1x2\n",            // dimensiune negativă
        "Grid 3x2\n#.#\n#.#\n",    // cuvânt-cheie greșit
        ""};
    for (const char* text : badInputs) {
        std::istringstream in(text);
        Board b(2, 2, CellType::Dot);
        in >> b;
        CHECK(!in);
        CHECK(b == Board(2, 2, CellType::Dot));
    }
}

TEST(Board, CopiesWithStlAlgorithms) {
    Board source(2, 2, CellType::Dot);
    source.at(1, 0) = CellType::Wall;
    std::vector<CellType> target;
    std::copy(source.cells.begin(), source.cells.end(), std::back_inserter(target));
    CHECK(std::equal(target.begin(), target.end(), source.cells.begin(), source.cells.end()));
    CHECK_EQ(std::count(target.begin(), target.end(), CellType::Wall), 1);
}
