/**
 * @file    test_engine.cpp
 * @brief   Teste unitare pentru GameEngine (motorul jocului).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <algorithm>
#include <array>
#include <fstream>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "Game.hpp"
#include "GameEngine.hpp"
#include "TestFramework.hpp"

using namespace pacman;

TEST(Engine, LoadLevelValidation) {
    GameEngine engine;
    CHECK(!engine.loadLevel({}));
    CHECK(!engine.loadLevel({"#####", "#P.#"}));     // rânduri de lungimi diferite
    CHECK(!engine.loadLevel({"#####", "#...#"}));    // fără Pacman
    CHECK(!engine.loadLevel({"#####", "#PP.#"}));    // doi Pacman
    CHECK(!engine.loadLevel({"#####", "#P?.#"}));    // caracter necunoscut
    CHECK(engine.loadLevel({"#####", "#Po.#", "#####"}));
    CHECK(engine.dotsRemaining() == 2);
    CHECK(engine.state() == GameState::Menu);
}

TEST(Engine, LoadLevelFromStream) {
    const std::vector<std::string> layout = Game::defaultLevel();

    // scrierea motorului în formatul nivelului reproduce șablonul (stream round trip)
    GameEngine engine;
    CHECK(engine.loadLevel(layout));
    std::ostringstream dump;
    dump << engine;
    std::string expected;
    for (const std::string& row : layout) {
        expected += row + "\n";
    }
    CHECK(dump.str() == expected);

    // citire din flux, cu comentarii, sfârșit de linie Windows și rânduri goale la capete
    std::istringstream text("; comentariu\r\n\r\n#####\r\n#P.o#\r\n#####\r\n\r\n");
    GameEngine fromStream;
    CHECK(fromStream.loadLevel(text));
    CHECK(fromStream.board().width == 5 && fromStream.board().height == 3);
    CHECK(fromStream.dotsRemaining() == 2);

    // rândurile scurte se completează cu spații (spațiile de la capăt pot dispărea la editare)
    std::istringstream ragged("#####\n#P.#\n#####\n");
    GameEngine padded;
    CHECK(padded.loadLevel(ragged));
    CHECK(padded.board().width == 5 && padded.board().at(4, 1) == CellType::Empty);

    // flux gol / fără Pacman / cu caractere greșite
    std::istringstream empty("");
    CHECK(!padded.loadLevel(empty));
    std::istringstream noPacman("###\n#.#\n###\n");
    CHECK(!padded.loadLevel(noPacman));

    // nivel nejucabil: punct izolat de pereți => respins
    CHECK(!padded.loadLevel(std::vector<std::string>{"#####", "#P#.#", "#####"}));

    // fișierul levels/level1.txt (dacă testele rulează din rădăcina proiectului)
    std::ifstream file("levels/level1.txt");
    if (file) {
        GameEngine fromFile;
        CHECK(fromFile.loadLevel(file));
        std::ostringstream fileDump;
        fileDump << fromFile;
        CHECK(fileDump.str() == expected);
    } else {
        std::cerr << "(avertisment) levels/level1.txt nu a fost gasit; rulati testele din radacina proiectului\n";
    }
}

TEST(Engine, SharedConfiguration) {
    auto config = std::make_shared<const GameConfig>(2, 10, 1, 2, 3);
    GameEngine first(config);
    GameEngine second(config);
    CHECK(&first.config() == &second.config());  // același obiect, fără copii
    CHECK(first.config().initialLives == 2);

    auto invalid = std::make_shared<GameConfig>();
    invalid->initialLives = 0;
    const std::shared_ptr<const GameConfig> invalidConst = invalid;
    GameEngine fallback(invalidConst);
    CHECK(fallback.config().isValid());  // configurația greșită este înlocuită cu cea implicită
    const std::shared_ptr<const GameConfig> nothing;
    GameEngine nullConfig(nothing);
    CHECK(nullConfig.config().isValid());
}

TEST(Engine, WinningTheGame) {
    GameEngine engine;
    CHECK(engine.loadLevel({"#####", "#P..#", "#####"}));
    engine.handleCommand(Command::MoveRight);
    CHECK(engine.isRunning());
    engine.update();
    engine.update();
    CHECK(engine.state() == GameState::Won);
    CHECK(engine.score().current == 20);
    engine.handleCommand(Command::MoveRight);  // joc nou
    CHECK(engine.isRunning() && engine.dotsRemaining() == 2 && engine.score().current == 0);
    CHECK(engine.score().best == 20);
}

TEST(Engine, PauseAndQuit) {
    GameEngine engine;
    CHECK(engine.loadLevel({"#####", "#P..#", "#####"}));
    engine.handleCommand(Command::MoveRight);
    engine.handleCommand(Command::Pause);
    CHECK(engine.state() == GameState::Paused);
    engine.update();
    CHECK(engine.dotsRemaining() == 2);  // în pauză nu se mișcă nimic
    engine.handleCommand(Command::Pause);
    CHECK(engine.isRunning());
    engine.handleCommand(Command::Quit);
    CHECK(engine.quitRequested());
}

TEST(Engine, LosingTheGame) {
    GameEngine engine;
    CHECK(engine.loadLevel({"########", "#P....G#", "########"}));
    engine.start();  // Pacman stă pe loc, fantoma îl urmărește
    for (int i = 0; i < 5000 && engine.state() == GameState::Running; ++i) {
        engine.update();
    }
    CHECK(engine.state() == GameState::Lost);
    CHECK(engine.pacman().lives == 0);
}

TEST(Engine, PowerPelletFrightensGhosts) {
    GameEngine engine;
    CHECK(engine.loadLevel({"#########", "#Po....G#", "#########"}));
    engine.handleCommand(Command::MoveRight);
    engine.update();  // mănâncă bila de putere
    bool frightened = false;
    for (const Ghost& g : engine.ghosts()) {
        frightened = frightened || g.isVulnerable();
    }
    CHECK(frightened);
    CHECK(engine.score().current == 50);
}

TEST(Engine, RandomPlayKeepsInvariants) {
    GameEngine engine;
    const std::vector<std::string> level = {
        "#####################", "#o........#........o#", "#.###.###.#.###.###.#",
        "#...................#", "#.###.#.#####.#.###.#", "#.....#...#...#.....#",
        "#####.### # ###.#####", "     .  #GGG#  .     ", "#####.# ##### #.#####",
        "#.....#...#...#.....#", "#.###.###.#.###.###.#", "#o..#.....P.....#..o#",
        "#.###.#.#####.#.###.#", "#...................#", "#####################"};
    CHECK(engine.loadLevel(level));
    CHECK(engine.ghosts().size() == 3);

    std::mt19937 rng(12345);
    const std::array<Command, 7> commands{{Command::MoveUp, Command::MoveDown, Command::MoveLeft,
                                           Command::MoveRight, Command::Pause, Command::None,
                                           Command::None}};
    for (int i = 0; i < 30000; ++i) {
        engine.handleCommand(commands[rng() % 7]);
        engine.update();

        const Board& board = engine.board();
        const Position pac = engine.pacman().position;
        if (!board.isWalkable(pac, false)) {
            std::cerr << "Pacman intr-un perete la pasul " << i << "\n";
            CHECK(false);
            return;
        }
        for (const Ghost& g : engine.ghosts()) {
            if (!board.isWalkable(g.position, true)) {
                std::cerr << "Fantoma intr-un perete la pasul " << i << "\n";
                CHECK(false);
                return;
            }
        }
        const int onBoard = board.count(CellType::Dot) + board.count(CellType::PowerPellet);
        if (onBoard != engine.dotsRemaining()) {
            std::cerr << "dotsRemaining inconsistent la pasul " << i << "\n";
            CHECK(false);
            return;
        }
    }
}

TEST(Engine, LevelAnalysisWithStl) {
    // toString întoarce std::string
    const std::string left = toString(Direction::Left);
    CHECK(left == "Left");
    CHECK(std::string(toString(GhostMode::Frightened)) + "!" == "Frightened!");

    // Board: copiere cu std::copy, comparare cu std::equal
    Board a(3, 3, CellType::Dot);
    Board b(a);
    CHECK(a == b);
    b.at(2, 2) = CellType::Empty;
    CHECK(a != b);
    CHECK(std::count(b.cells.begin(), b.cells.end(), CellType::Dot) == 8);

    // Board::positionsOf (std::set) și reachableFrom (parcurgere în lățime cu tunel)
    GameEngine engine;
    CHECK(engine.loadLevel({"#####", "#Po.#", "#####"}));
    const std::set<Position> dots = engine.board().positionsOf(CellType::Dot);
    CHECK(dots.size() == 1 && *dots.begin() == Position(3, 1));
    const std::set<Position> reach = engine.board().reachableFrom(engine.pacman().position);
    CHECK(reach.size() == 3);
    CHECK(std::includes(reach.begin(), reach.end(), dots.begin(), dots.end()));

    // tunelul: rândul 1 are marginile deschise, deci celula 3 se atinge și prin stânga
    CHECK(engine.loadLevel({"#####", " P.. ", "#####"}));
    const std::set<Position> tunnel = engine.board().reachableFrom(Position(1, 1));
    CHECK(tunnel.count(Position(4, 1)) == 1 && tunnel.count(Position(0, 1)) == 1);

    // Position ca cheie în std::map și std::set (folosește operator<)
    std::map<Position, int> visits;
    ++visits[Position(1, 2)];
    ++visits[Position(1, 2)];
    ++visits[Position(0, 5)];
    CHECK(visits.size() == 2 && visits.at(Position(1, 2)) == 2);
    CHECK(visits.begin()->first == Position(0, 5));  // ordonat

    // std::sort + std::find_if pe fantome
    std::vector<Ghost> ghosts{Ghost(GhostType::Clyde, Position(5, 0)),
                              Ghost(GhostType::Blinky, Position(1, 0)),
                              Ghost(GhostType::Pinky, Position(3, 0))};
    std::sort(ghosts.begin(), ghosts.end(),
              [](const Ghost& x, const Ghost& y) { return x.position < y.position; });
    CHECK(ghosts.front().type == GhostType::Blinky && ghosts.back().type == GhostType::Clyde);
    const auto pinky = std::find_if(ghosts.begin(), ghosts.end(),
                                    [](const Ghost& g) { return g.type == GhostType::Pinky; });
    CHECK(pinky != ghosts.end() && pinky->position == Position(3, 0));
    CHECK(std::any_of(ghosts.begin(), ghosts.end(), [](const Ghost& g) { return g.isDangerous(); }));
    CHECK(std::none_of(ghosts.begin(), ghosts.end(), [](const Ghost& g) { return g.isVulnerable(); }));
}
