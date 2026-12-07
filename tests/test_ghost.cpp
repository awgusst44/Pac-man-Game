/**
 * @file    test_ghost.cpp
 * @brief   Teste unitare pentru clasa Ghost (biblioteca pacman_ghost).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <algorithm>
#include <sstream>
#include <vector>

#include "Ghost.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;

TEST(Ghost, DefaultConstructor) {
    const Ghost g;
    CHECK_EQ(g.type, GhostType::Blinky);
    CHECK_EQ(g.mode, GhostMode::Scatter);
    CHECK(g.position == Position());
    CHECK_EQ(g.direction, Direction::None);
    CHECK_EQ(g.frightenedTicks, 0);
}

TEST(Ghost, ParameterConstructor) {
    const Ghost g(GhostType::Clyde, Position(7, 8));
    CHECK_EQ(g.type, GhostType::Clyde);
    CHECK(g.position == Position(7, 8));
    CHECK(g.spawn == Position(7, 8));
    CHECK_EQ(g.mode, GhostMode::Scatter);
}

TEST(Ghost, CopyConstructorIsIndependent) {
    Ghost original(GhostType::Pinky, Position(1, 1));
    Ghost copy(original);
    CHECK(copy == original);
    copy.markEaten();
    CHECK_EQ(original.mode, GhostMode::Scatter);
}

TEST(Ghost, AssignmentCopiesAllFields) {
    Ghost a(GhostType::Inky, Position(3, 3));
    a.frighten(9);
    Ghost b;
    b = a;
    CHECK(b == a);
    CHECK(b.isVulnerable());
    Ghost& alias = b;
    b = alias;  // auto-atribuire
    CHECK(b == a);
}

TEST(Ghost, EqualityComparesEveryField) {
    const Ghost base(GhostType::Pinky, Position(2, 2));
    Ghost other(base);
    CHECK(other == base);
    other.mode = GhostMode::Chase;
    CHECK(other != base);
    other = base;
    other.position = Position(3, 2);
    CHECK(other != base);
    other = base;
    other.type = GhostType::Inky;
    CHECK(other != base);
}

TEST(Ghost, FrightenMakesVulnerableAndReversesDirection) {
    Ghost g(GhostType::Blinky, Position(1, 1));
    g.direction = Direction::Left;
    g.frighten(5);
    CHECK(g.isVulnerable());
    CHECK(!g.isDangerous());
    CHECK_EQ(g.frightenedTicks, 5);
    CHECK_EQ(g.direction, Direction::Right);
}

TEST(Ghost, EatenGhostCannotBeFrightened) {
    Ghost g;
    g.markEaten();
    g.frighten(10);
    CHECK_EQ(g.mode, GhostMode::Eaten);
    CHECK_EQ(g.frightenedTicks, 0);
}

TEST(Ghost, TickCountsDownThenReturnsToChase) {
    Ghost g;
    g.frighten(2);
    g.tick();
    CHECK(g.isVulnerable());
    CHECK_EQ(g.frightenedTicks, 1);
    g.tick();
    CHECK_EQ(g.mode, GhostMode::Chase);
    CHECK_EQ(g.frightenedTicks, 0);
    CHECK(g.isDangerous());
}

TEST(Ghost, TickDoesNothingWhenNotFrightened) {
    Ghost g;
    g.mode = GhostMode::Chase;
    g.tick();
    CHECK_EQ(g.mode, GhostMode::Chase);
    g.markEaten();
    g.tick();
    CHECK_EQ(g.mode, GhostMode::Eaten);
}

TEST(Ghost, MarkEatenStopsTimer) {
    Ghost g;
    g.frighten(7);
    g.markEaten();
    CHECK_EQ(g.mode, GhostMode::Eaten);
    CHECK_EQ(g.frightenedTicks, 0);
}

TEST(Ghost, ResetReturnsToSpawn) {
    Ghost g(GhostType::Clyde, Position(5, 5));
    g.position = Position(9, 1);
    g.direction = Direction::Up;
    g.frighten(4);
    g.reset();
    CHECK(g.position == Position(5, 5));
    CHECK_EQ(g.direction, Direction::None);
    CHECK_EQ(g.mode, GhostMode::Scatter);
    CHECK_EQ(g.frightenedTicks, 0);
}

TEST(Ghost, PredicatesForEveryMode) {
    struct Case {
        GhostMode mode;
        bool vulnerable;
        bool dangerous;
    };
    const Case cases[] = {{GhostMode::Chase, false, true},
                          {GhostMode::Scatter, false, true},
                          {GhostMode::Frightened, true, false},
                          {GhostMode::Eaten, false, false}};
    for (const Case& c : cases) {
        Ghost g;
        g.mode = c.mode;
        CHECK_EQ(g.isVulnerable(), c.vulnerable);
        CHECK_EQ(g.isDangerous(), c.dangerous);
    }
}

TEST(Ghost, StreamOutputFormat) {
    Ghost g(GhostType::Blinky, Position(1, 2));
    std::ostringstream out;
    out << g;
    CHECK_EQ(out.str(),
             std::string("Ghost type=Blinky mode=Scatter pos=(1,2) spawn=(1,2) dir=None frightened=0"));
}

TEST(Ghost, StreamRoundTrip) {
    Ghost g(GhostType::Inky, Position(1, 2));
    g.frighten(12);
    g.position = Position(4, 4);
    CHECK(testsupport::roundTrip(g));
}

TEST(Ghost, StreamInputRejectsBadFormatAndKeepsObject) {
    const char* badInputs[] = {
        "Ghost type=Casper mode=Chase pos=(1,1) spawn=(1,1) dir=None frightened=0",
        "Ghost type=Inky mode=Sleepy pos=(1,1) spawn=(1,1) dir=None frightened=0",
        "Ghost type=Inky mode=Chase pos=(1,1) spawn=(1,1) dir=None",
        ""};
    for (const char* text : badInputs) {
        std::istringstream in(text);
        Ghost g(GhostType::Pinky, Position(2, 2));
        in >> g;
        CHECK(!in);
        CHECK(g == Ghost(GhostType::Pinky, Position(2, 2)));
    }
}

TEST(Ghost, CanBeSortedAndSearched) {
    std::vector<Ghost> ghosts{Ghost(GhostType::Clyde, Position(5, 0)),
                              Ghost(GhostType::Blinky, Position(1, 0)),
                              Ghost(GhostType::Pinky, Position(3, 0))};
    std::sort(ghosts.begin(), ghosts.end(),
              [](const Ghost& a, const Ghost& b) { return a.position < b.position; });
    CHECK_EQ(ghosts.front().type, GhostType::Blinky);
    CHECK_EQ(ghosts.back().type, GhostType::Clyde);
    const auto pinky = std::find_if(ghosts.begin(), ghosts.end(),
                                    [](const Ghost& g) { return g.type == GhostType::Pinky; });
    REQUIRE(pinky != ghosts.end());
    CHECK(pinky->position == Position(3, 0));
    CHECK(std::all_of(ghosts.begin(), ghosts.end(), [](const Ghost& g) { return g.isDangerous(); }));
}
