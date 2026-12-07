/**
 * @file    test_gameconfig.cpp
 * @brief   Teste unitare pentru clasa GameConfig (biblioteca pacman_config).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <sstream>

#include "GameConfig.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;

TEST(GameConfig, DefaultConstructorUsesDocumentedValues) {
    const GameConfig c;
    CHECK_EQ(c.initialLives, 3);
    CHECK_EQ(c.frightenedDuration, 40);
    CHECK_EQ(c.dotPoints, 10);
    CHECK_EQ(c.powerPelletPoints, 50);
    CHECK_EQ(c.ghostPoints, 200);
    CHECK_EQ(c.scatterTicks, 30);
    CHECK_EQ(c.chaseTicks, 80);
    CHECK_EQ(c.ghostSpeedDivider, 2);
    CHECK_EQ(c.tickMillis, 120);
    CHECK(c.isValid());
}

TEST(GameConfig, ParameterConstructorKeepsOtherDefaults) {
    const GameConfig c(5, 60, 1, 2, 3);
    CHECK_EQ(c.initialLives, 5);
    CHECK_EQ(c.frightenedDuration, 60);
    CHECK_EQ(c.dotPoints, 1);
    CHECK_EQ(c.powerPelletPoints, 2);
    CHECK_EQ(c.ghostPoints, 3);
    CHECK_EQ(c.scatterTicks, 30);
    CHECK_EQ(c.tickMillis, 120);
}

TEST(GameConfig, CopyConstructorAndAssignment) {
    GameConfig original(2, 10, 1, 1, 1);
    original.tickMillis = 50;
    GameConfig copy(original);
    CHECK(copy == original);
    GameConfig assigned;
    assigned = original;
    CHECK(assigned == original);
    GameConfig& alias = assigned;
    assigned = alias;  // auto-atribuire
    CHECK(assigned == original);
}

TEST(GameConfig, EqualityComparesEveryField) {
    const GameConfig base;
    GameConfig other;
    CHECK(other == base);
    other.tickMillis = 50;
    CHECK(other != base);
    other = base;
    other.ghostPoints = 1;
    CHECK(other != base);
    other = base;
    other.scatterTicks = 31;
    CHECK(other != base);
}

TEST(GameConfig, IsValidRejectsImpossibleValues) {
    GameConfig c;
    c.initialLives = 0;
    CHECK(!c.isValid());
    c = GameConfig();
    c.frightenedDuration = 0;
    CHECK(!c.isValid());
    c = GameConfig();
    c.dotPoints = -1;
    CHECK(!c.isValid());
    c = GameConfig();
    c.scatterTicks = 0;
    CHECK(!c.isValid());
    c = GameConfig();
    c.chaseTicks = 0;
    CHECK(!c.isValid());
    c = GameConfig();
    c.ghostSpeedDivider = 0;
    CHECK(!c.isValid());
    c = GameConfig();
    c.tickMillis = 0;
    CHECK(!c.isValid());
}

TEST(GameConfig, IsValidAcceptsZeroPoints) {
    GameConfig c;
    c.dotPoints = 0;
    c.powerPelletPoints = 0;
    c.ghostPoints = 0;
    CHECK(c.isValid());
}

TEST(GameConfig, StreamOutputFormat) {
    std::ostringstream out;
    out << GameConfig();
    CHECK_EQ(out.str(), std::string("GameConfig lives=3 frightened=40 dot=10 pellet=50 ghost=200 "
                                    "scatter=30 chase=80 divider=2 tick=120"));
}

TEST(GameConfig, StreamRoundTrip) {
    GameConfig c(4, 55, 11, 51, 201);
    c.tickMillis = 99;
    CHECK(testsupport::roundTrip(c));
}

TEST(GameConfig, StreamInputRejectsBadFormatAndKeepsObject) {
    const char* badInputs[] = {
        "GameConfig lives=3 frightened=40",                                   // incomplet
        "GameConfig lives=x frightened=40 dot=10 pellet=50 ghost=200 scatter=30 chase=80 divider=2 tick=120",
        "Config lives=3 frightened=40 dot=10 pellet=50 ghost=200 scatter=30 chase=80 divider=2 tick=120",
        ""};
    for (const char* text : badInputs) {
        std::istringstream in(text);
        GameConfig c(7, 7, 7, 7, 7);
        in >> c;
        CHECK(!in);
        CHECK(c == GameConfig(7, 7, 7, 7, 7));
    }
}
