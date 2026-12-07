/**
 * @file    test_storage.cpp
 * @brief   Teste unitare pentru ScoreStorage: fișier text și SQLite (bibliotecă externă).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

#include "Game.hpp"
#include "HighScores.hpp"
#include "ScoreStorage.hpp"
#include "SqliteScoreStorage.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;
using testsupport::RecordingRenderer;
using testsupport::ScriptedListener;

namespace {

/// Tabela folosită în mai multe teste: Bob 900, Cris 600, Ana 300.
HighScores sampleTable(std::size_t capacity = 3) {
    HighScores table(capacity);
    table.add("Ana", 300);
    table.add("Bob", 900);
    table.add("Cris", 600);
    return table;
}

}  // namespace

// ------------------------------------------------------------------------- fișier text

TEST(Storage, TextBackendReportsMissingFile) {
    const std::string path = "test_storage_missing.tmp";
    std::remove(path.c_str());
    std::unique_ptr<ScoreStorage> storage = std::make_unique<TextScoreStorage>(path);
    HighScores table(3);
    CHECK(!storage->load(table));
    CHECK(table.empty());
}

TEST(Storage, TextBackendRoundTrip) {
    const std::string path = "test_storage_text.tmp";
    std::remove(path.c_str());
    std::unique_ptr<ScoreStorage> storage = std::make_unique<TextScoreStorage>(path);
    const HighScores table = sampleTable();
    CHECK(storage->save(table));
    HighScores loaded(3);
    CHECK(storage->load(loaded));
    CHECK(loaded == table);
    std::remove(path.c_str());
}

TEST(Storage, TextBackendDescription) {
    TextScoreStorage storage("scoruri.txt");
    CHECK_EQ(storage.description(), std::string("text: scoruri.txt"));
}

// ------------------------------------------------------------------------- SQLite

TEST(Storage, SqliteOpensInMemoryDatabase) {
    SqliteScoreStorage memory(":memory:");
    CHECK(memory.isOpen());
    CHECK(memory.lastError().empty());
    CHECK_EQ(memory.description(), std::string("SQLite: :memory:"));
}

TEST(Storage, SqliteReportsLibraryVersion) {
    CHECK(!SqliteScoreStorage::libraryVersion().empty());
}

TEST(Storage, SqliteNewDatabaseLoadsEmptyTable) {
    SqliteScoreStorage memory(":memory:");
    HighScores table(3);
    CHECK(memory.load(table));  // tabelul există, dar este gol
    CHECK(table.empty());
}

TEST(Storage, SqliteSaveThenLoadRoundTrip) {
    SqliteScoreStorage memory(":memory:");
    const HighScores table = sampleTable();
    CHECK(memory.save(table));
    HighScores loaded(3);
    CHECK(memory.load(loaded));
    CHECK(loaded == table);
}

TEST(Storage, SqliteSaveReplacesContentWithoutDuplicates) {
    SqliteScoreStorage memory(":memory:");
    const HighScores table = sampleTable();
    CHECK(memory.save(table));
    CHECK(memory.save(table));  // a doua salvare nu acumulează duplicate
    HighScores loaded(10);
    CHECK(memory.load(loaded));
    CHECK_EQ(loaded.entries().size(), 3);
}

TEST(Storage, SqliteKeepsNewEntriesAfterUpdate) {
    SqliteScoreStorage memory(":memory:");
    HighScores table = sampleTable();
    memory.save(table);
    table.add("Dan", 700);
    CHECK(memory.save(table));
    HighScores updated(3);
    CHECK(memory.load(updated));
    CHECK(updated == table);
    CHECK(updated.entries()[1] == ScoreEntry("Dan", 700));
}

TEST(Storage, SqliteLoadRespectsTableCapacity) {
    SqliteScoreStorage memory(":memory:");
    memory.save(sampleTable());
    HighScores top2(2);
    CHECK(memory.load(top2));  // SELECT ... LIMIT 2
    REQUIRE(top2.entries().size() == 2);
    CHECK_EQ(top2.entries()[0].name, std::string("Bob"));
    CHECK_EQ(top2.entries()[1].name, std::string("Cris"));
}

TEST(Storage, SqlitePersistsDataInFile) {
    const std::string path = "test_storage_file.db";
    std::remove(path.c_str());
    const HighScores table = sampleTable();
    {
        SqliteScoreStorage first(path);
        CHECK(first.isOpen());
        CHECK(first.save(table));
    }  // conexiunea se închide aici (std::unique_ptr cu ștergător propriu)
    {
        SqliteScoreStorage second(path);
        HighScores reloaded(3);
        CHECK(second.isOpen());
        CHECK(second.load(reloaded));
        CHECK(reloaded == table);
    }
    std::remove(path.c_str());
}

TEST(Storage, SqliteInvalidPathFailsWithoutThrowing) {
    SqliteScoreStorage broken("/folder/care/nu/exista/scoruri.db");
    CHECK(!broken.isOpen());
    CHECK(!broken.lastError().empty());
    HighScores table(3);
    CHECK(!broken.load(table));
    CHECK(!broken.save(sampleTable()));
}

TEST(Storage, BackendsAreInterchangeableThroughInterface) {
    std::vector<std::unique_ptr<ScoreStorage>> backends;
    backends.push_back(std::make_unique<SqliteScoreStorage>(":memory:"));
    const std::string path = "test_storage_polymorphic.tmp";
    std::remove(path.c_str());
    backends.push_back(std::make_unique<TextScoreStorage>(path));

    const HighScores table = sampleTable();
    for (const std::unique_ptr<ScoreStorage>& backend : backends) {
        CHECK(backend->save(table));
        HighScores loaded(3);
        CHECK(backend->load(loaded));
        CHECK(loaded == table);
    }
    std::remove(path.c_str());
}

// ------------------------------------------------------------------------- Game + SQLite

TEST(Storage, GameSavesFinishedGameInSqliteFile) {
    const std::string path = "test_storage_game.db";
    std::remove(path.c_str());
    {
        Game game(std::make_unique<RecordingRenderer>(),
                  std::make_unique<ScriptedListener>(std::vector<Command>{Command::MoveRight}), nullptr,
                  "Sql Player");
        game.setStorage(std::make_unique<SqliteScoreStorage>(path));
        REQUIRE(game.loadLevel({"#####", "#P..#", "#####"}));
        game.step();
        game.step();
        CHECK(game.engine().state() == GameState::Won);
    }
    SqliteScoreStorage check(path);
    HighScores stored(5);
    CHECK(check.load(stored));
    REQUIRE(stored.entries().size() == 1);
    CHECK(stored.entries().front() == ScoreEntry("Sql_Player", 20));
    std::remove(path.c_str());
}
