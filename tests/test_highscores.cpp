/**
 * @file    test_highscores.cpp
 * @brief   Teste unitare pentru ScoreEntry și HighScores (biblioteca pacman_highscores).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <optional>
#include <sstream>
#include <vector>

#include "HighScores.hpp"
#include "TestFramework.hpp"

using namespace pacman;

// ----------------------------------------------------------------------------------- ScoreEntry

TEST(ScoreEntry, DefaultAndParameterConstructors) {
    const ScoreEntry empty;
    CHECK(empty.name.empty());
    CHECK_EQ(empty.score, 0);
    const ScoreEntry entry("Ana", 300);
    CHECK_EQ(entry.name, std::string("Ana"));
    CHECK_EQ(entry.score, 300);
}

TEST(ScoreEntry, Equality) {
    CHECK(ScoreEntry("Ana", 1) == ScoreEntry("Ana", 1));
    CHECK(ScoreEntry("Ana", 1) != ScoreEntry("Ana", 2));
    CHECK(ScoreEntry("Ana", 1) != ScoreEntry("Bob", 1));
}

TEST(ScoreEntry, StreamFormatAndRoundTrip) {
    std::ostringstream out;
    out << ScoreEntry("Ana", 1200);
    CHECK_EQ(out.str(), std::string("Ana 1200"));

    std::istringstream in("Bob 800");
    ScoreEntry entry;
    in >> entry;
    CHECK(static_cast<bool>(in));
    CHECK(entry == ScoreEntry("Bob", 800));
}

TEST(ScoreEntry, StreamInputRejectsBadFormatAndKeepsObject) {
    std::istringstream in("Ana abc");
    ScoreEntry entry("Keep", 5);
    in >> entry;
    CHECK(!in);
    CHECK(entry == ScoreEntry("Keep", 5));
}

TEST(ScoreEntry, IteratorsReadAndWriteManyEntries) {
    std::istringstream in("Ana 10 Bob 20 Cris 30");
    const std::vector<ScoreEntry> all((std::istream_iterator<ScoreEntry>(in)),
                                      std::istream_iterator<ScoreEntry>());
    REQUIRE(all.size() == 3);
    CHECK(all[2] == ScoreEntry("Cris", 30));

    std::ostringstream out;
    std::copy(all.begin(), all.end(), std::ostream_iterator<ScoreEntry>(out, ";"));
    CHECK_EQ(out.str(), std::string("Ana 10;Bob 20;Cris 30;"));
}

// ----------------------------------------------------------------------------------- HighScores

TEST(HighScores, StartsEmpty) {
    const HighScores table(3);
    CHECK(table.empty());
    CHECK_EQ(table.capacity(), 3);
    CHECK(!table.best().has_value());
    CHECK_EQ(table.total(), 0);
}

TEST(HighScores, CapacityIsAtLeastOne) {
    CHECK_EQ(HighScores(0).capacity(), 1);
}

TEST(HighScores, AddKeepsDescendingOrder) {
    HighScores table(5);
    CHECK(table.add("Ana", 300));
    CHECK(table.add("Bob", 900));
    CHECK(table.add("Cris", 600));
    REQUIRE(table.entries().size() == 3);
    CHECK(table.entries()[0] == ScoreEntry("Bob", 900));
    CHECK(table.entries()[1] == ScoreEntry("Cris", 600));
    CHECK(table.entries()[2] == ScoreEntry("Ana", 300));
}

TEST(HighScores, EqualScoresAreOrderedByName) {
    HighScores table(5);
    table.add("Zed", 100);
    table.add("Abe", 100);
    CHECK_EQ(table.entries()[0].name, std::string("Abe"));
}

TEST(HighScores, ZeroOrNegativeScoresDoNotQualify) {
    HighScores table(3);
    CHECK(!table.qualifies(0));
    CHECK(!table.qualifies(-5));
    CHECK(!table.add("Zero", 0));
    CHECK(table.empty());
}

TEST(HighScores, FullTableKeepsOnlyBest) {
    HighScores table(3);
    table.add("Ana", 300);
    table.add("Bob", 900);
    table.add("Cris", 600);
    CHECK(!table.qualifies(200));
    CHECK(!table.qualifies(300));  // egal cu ultimul loc: nu intră
    CHECK(!table.add("Dan", 200));
    CHECK(table.qualifies(700));
    CHECK(table.add("Dan", 700));
    CHECK_EQ(table.entries().size(), 3);
    CHECK_EQ(table.rankOf("Ana"), 0);  // a fost eliminat
    CHECK_EQ(table.rankOf("Dan"), 2);
}

TEST(HighScores, BestRankAndTotal) {
    HighScores table(5);
    table.add("Ana", 300);
    table.add("Bob", 900);
    table.add("Cris", 600);
    const std::optional<ScoreEntry> best = table.best();  // copie: nu o referință la un temporar
    REQUIRE(best.has_value());
    CHECK_EQ(best->name, std::string("Bob"));
    CHECK_EQ(table.rankOf("Bob"), 1);
    CHECK_EQ(table.rankOf("Cris"), 2);
    CHECK_EQ(table.rankOf("Nimeni"), 0);
    CHECK_EQ(table.total(), 1800);
}

TEST(HighScores, ForPlayerFiltersByName) {
    HighScores table(5);
    table.add("Eli", 100);
    table.add("Eli", 500);
    table.add("Fay", 300);
    const std::vector<ScoreEntry> eli = table.forPlayer("Eli");
    REQUIRE(eli.size() == 2);
    CHECK_EQ(eli.front().score, 500);
    CHECK(table.forPlayer("Nimeni").empty());
}

TEST(HighScores, SanitizeName) {
    CHECK_EQ(HighScores::sanitizeName("Ana Maria"), std::string("Ana_Maria"));
    CHECK_EQ(HighScores::sanitizeName(""), std::string("Player"));
    CHECK_EQ(HighScores::sanitizeName("UnNumeFoarteLungDeTot").size(), 12);
    CHECK_EQ(HighScores::sanitizeName("a\tb"), std::string("a_b"));
}

TEST(HighScores, AddSanitizesTheName) {
    HighScores table(3);
    table.add("Ana Maria", 10);
    CHECK_EQ(table.entries().front().name, std::string("Ana_Maria"));
    CHECK_EQ(table.rankOf("Ana Maria"), 1);  // căutarea curăță și ea numele
}

TEST(HighScores, AssignDropsInvalidEntriesAndTrims) {
    HighScores table(2);
    table.assign({ScoreEntry("A", 10), ScoreEntry("B", 30), ScoreEntry("C", 20),
                  ScoreEntry("Neg", -5), ScoreEntry("", 99)});
    REQUIRE(table.entries().size() == 2);
    CHECK_EQ(table.entries()[0].name, std::string("B"));
    CHECK_EQ(table.entries()[1].name, std::string("C"));
}

TEST(HighScores, SaveAndLoadThroughStreams) {
    HighScores table(3);
    table.add("Ana", 300);
    table.add("Bob", 900);
    std::stringstream stream;
    table.save(stream);
    HighScores restored(3);
    restored.load(stream);
    CHECK(restored == table);
}

TEST(HighScores, LoadSortsTrimsAndIgnoresBadEntries) {
    std::istringstream in("Ana 100\nBob 900\nCris 500\nDan 300\nEli -5\n");
    HighScores table(3);
    table.load(in);
    REQUIRE(table.entries().size() == 3);
    CHECK_EQ(table.entries()[0].name, std::string("Bob"));
    CHECK_EQ(table.entries()[1].name, std::string("Cris"));
    CHECK_EQ(table.entries()[2].name, std::string("Dan"));
}

TEST(HighScores, FileRoundTrip) {
    const std::string path = "test_highscores_file.tmp";
    std::remove(path.c_str());
    HighScores table(3);
    table.add("Ana", 300);
    CHECK(table.saveToFile(path));
    HighScores loaded(3);
    CHECK(loaded.loadFromFile(path));
    CHECK(loaded == table);
    std::remove(path.c_str());
    CHECK(!loaded.loadFromFile("fisier_care_nu_exista.tmp"));
}

TEST(HighScores, PrintShowsNamesAndScores) {
    HighScores table(3);
    table.add("Ana", 1200);
    std::ostringstream out;
    table.print(out);
    CHECK(out.str().find("Ana") != std::string::npos);
    CHECK(out.str().find("1200") != std::string::npos);

    std::ostringstream emptyOut;
    HighScores(3).print(emptyOut);
    CHECK(emptyOut.str().find("niciun scor") != std::string::npos);
}

TEST(HighScores, EqualityComparesCapacityAndEntries) {
    HighScores a(3);
    HighScores b(3);
    CHECK(a == b);
    a.add("Ana", 10);
    CHECK(a != b);
    b.add("Ana", 10);
    CHECK(a == b);
    CHECK(HighScores(3) != HighScores(4));
}
