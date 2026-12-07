/**
 * @file    test_game.cpp
 * @brief   Teste unitare pentru Game și Renderer (clasă abstractă).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <algorithm>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <vector>

#include "Game.hpp"
#include "GameEngine.hpp"
#include "Renderer.hpp"
#include "ScoreStorage.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;
using testsupport::CallLog;
using testsupport::RecordingRenderer;
using testsupport::ScriptedListener;

static_assert(std::is_abstract<Renderer>::value, "Renderer trebuie sa fie clasa abstracta");
static_assert(!std::is_abstract<ConsoleRenderer>::value, "ConsoleRenderer trebuie sa fie concret");
static_assert(!std::is_abstract<RecordingRenderer>::value, "RecordingRenderer trebuie sa fie concret");
static_assert(std::has_virtual_destructor<Renderer>::value, "destructor virtual necesar");
static_assert(!std::is_copy_constructible<Renderer>::value, "Renderer nu se copiaza");

TEST(Game, AbstractRendererDrawsInOrder) {
    GameEngine engine;
    CHECK(engine.loadLevel({"#####", "#PGG#", "#...#", "#####"}));

    CallLog log = std::make_shared<std::vector<std::string>>();
    RecordingRenderer recorder(log);
    Renderer& renderer = recorder;  // utilizare polimorfă prin referință la clasa abstractă
    renderer.init();
    renderer.render(engine);
    renderer.shutdown();

    const std::vector<std::string> expected = {"init",   "begin",  "board", "ghost", "ghost",
                                               "pacman", "hud",    "status", "end",  "shutdown"};
    CHECK(*log == expected);

    // prin smart pointer la bază (destructor virtual => ștergere corectă, fără delete manual)
    CallLog log2 = std::make_shared<std::vector<std::string>>();
    std::unique_ptr<Renderer> owned = std::make_unique<RecordingRenderer>(log2);
    owned->render(engine);
    CHECK(log2->size() == 8);
}

TEST(Game, OwnsComponentsThroughSmartPointers) {
    CallLog log = std::make_shared<std::vector<std::string>>();
    const std::string scoresPath = "smoke_game_scores.tmp";
    std::remove(scoresPath.c_str());

    // Game primește Renderer și Listener prin unique_ptr (proprietate transmisă prin std::move)
    auto config = std::make_shared<const GameConfig>();
    Game game(std::make_unique<RecordingRenderer>(log),
              std::make_unique<ScriptedListener>(std::vector<Command>{Command::MoveRight}), config,
              "Tester Unu");
    CHECK(game.playerName() == "Tester_Unu");
    CHECK(config.use_count() >= 3);  // partajată între main, Game și GameEngine
    CHECK(!game.setStorage(std::make_unique<TextScoreStorage>(scoresPath)));  // nu există încă nimic de citit
    CHECK(game.loadLevel({"#####", "#P..#", "#####"}));

    game.step();
    CHECK(game.engine().isRunning());
    game.step();
    CHECK(game.engine().state() == GameState::Won);
    CHECK(game.engine().score().current == 20);
    CHECK(game.highScores().entries().size() == 1);
    CHECK(game.highScores().entries().front() == ScoreEntry("Tester_Unu", 20));
    game.step();  // fără comenzi: scorul nu se înregistrează a doua oară
    CHECK(game.highScores().entries().size() == 1);
    CHECK(std::count(log->begin(), log->end(), "begin") == 3);  // câte un cadru la fiecare pas

    // scorul a fost scris în fișier
    HighScores onDisk;
    CHECK(onDisk.loadFromFile(scoresPath) && onDisk.entries().size() == 1);
    std::remove(scoresPath.c_str());

    // joc întrerupt cu Q: finish() înregistrează scorul obținut până atunci
    Game quitter(std::make_unique<RecordingRenderer>(),
                 std::make_unique<ScriptedListener>(
                     std::vector<Command>{Command::MoveRight, Command::None, Command::Quit}),
                 nullptr, "Q");
    CHECK(quitter.loadLevel({"#########", "#P......#", "#########"}));
    quitter.step();
    quitter.step();
    quitter.step();
    CHECK(quitter.engine().quitRequested());
    quitter.finish();
    CHECK(quitter.engine().isRunning());  // jocul nu s-a terminat singur
    CHECK(quitter.highScores().entries().size() == 1 && quitter.highScores().best()->score == 30);

    // Renderer / Listener nuli => excepție
    CHECK_THROWS_AS(Game(nullptr, std::make_unique<ScriptedListener>(std::vector<Command>{}), nullptr, "X"),
                    std::invalid_argument);
    CHECK_THROWS_AS(Game(std::make_unique<RecordingRenderer>(), nullptr, nullptr, "X"),
                    std::invalid_argument);
}
