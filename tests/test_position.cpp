/**
 * @file    test_position.cpp
 * @brief   Teste unitare pentru clasa Position (biblioteca pacman_position).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <algorithm>
#include <map>
#include <set>
#include <sstream>
#include <vector>

#include "Position.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;

TEST(Position, DefaultConstructorIsOrigin) {
    const Position p;
    CHECK_EQ(p.x, 0);
    CHECK_EQ(p.y, 0);
}

TEST(Position, ParameterConstructor) {
    const Position p(3, -4);
    CHECK_EQ(p.x, 3);
    CHECK_EQ(p.y, -4);
}

TEST(Position, CopyConstructorCopiesValues) {
    const Position original(7, 8);
    Position copy(original);
    CHECK(copy == original);
    copy.x = 99;
    CHECK_EQ(original.x, 7);  // copiile sunt independente
}

TEST(Position, AssignmentCopiesValues) {
    const Position a(1, 2);
    Position b;
    b = a;
    CHECK(b == a);
}

TEST(Position, SelfAssignmentIsSafe) {
    Position a(5, 6);
    Position& alias = a;
    a = alias;
    CHECK(a == Position(5, 6));
}

TEST(Position, ChainedAssignment) {
    Position x;
    Position y;
    const Position z(8, 9);
    x = y = z;
    CHECK(x == z);
    CHECK(y == z);
}

TEST(Position, EqualityAndInequality) {
    CHECK(Position(1, 2) == Position(1, 2));
    CHECK(Position(1, 2) != Position(2, 1));
    CHECK(Position(1, 2) != Position(1, 3));
    CHECK(!(Position(1, 2) != Position(1, 2)));
}

TEST(Position, OrderingIsLexicographic) {
    CHECK(Position(1, 9) < Position(2, 0));   // întâi x
    CHECK(Position(1, 2) < Position(1, 3));   // apoi y
    CHECK(!(Position(1, 2) < Position(1, 2)));
    CHECK(Position(2, 0) > Position(1, 9));
    CHECK(Position(1, 2) <= Position(1, 2));
    CHECK(Position(1, 2) <= Position(1, 3));
    CHECK(Position(1, 2) >= Position(1, 2));
    CHECK(Position(2, 2) >= Position(1, 9));
}

TEST(Position, MovedInEveryDirection) {
    const Position p(5, 5);
    CHECK(p.moved(Direction::Up) == Position(5, 4));
    CHECK(p.moved(Direction::Down) == Position(5, 6));
    CHECK(p.moved(Direction::Left) == Position(4, 5));
    CHECK(p.moved(Direction::Right) == Position(6, 5));
    CHECK(p.moved(Direction::None) == p);
}

TEST(Position, MovedDoesNotModifyOriginal) {
    const Position p(1, 1);
    const Position q = p.moved(Direction::Right);
    CHECK(p == Position(1, 1));
    CHECK(q == Position(2, 1));
}

TEST(Position, DistanceSquared) {
    CHECK_EQ(Position(0, 0).distanceSquared(Position(3, 4)), 25);
    CHECK_EQ(Position(2, 2).distanceSquared(Position(2, 2)), 0);
    CHECK_EQ(Position(-1, -1).distanceSquared(Position(1, 1)), 8);
    CHECK_EQ(Position(1, 5).distanceSquared(Position(4, 1)), Position(4, 1).distanceSquared(Position(1, 5)));
}

TEST(Position, DirectionOffset) {
    CHECK(directionOffset(Direction::Up) == Position(0, -1));
    CHECK(directionOffset(Direction::Down) == Position(0, 1));
    CHECK(directionOffset(Direction::Left) == Position(-1, 0));
    CHECK(directionOffset(Direction::Right) == Position(1, 0));
    CHECK(directionOffset(Direction::None) == Position(0, 0));
}

TEST(Position, StreamOutputFormat) {
    std::ostringstream out;
    out << Position(-3, 12);
    CHECK_EQ(out.str(), std::string("(-3,12)"));
}

TEST(Position, StreamInputAcceptsSpaces) {
    std::istringstream in("  ( 5 , 6 )");
    Position p;
    in >> p;
    CHECK(static_cast<bool>(in));
    CHECK(p == Position(5, 6));
}

TEST(Position, StreamInputRejectsBadFormatAndKeepsObject) {
    const char* badInputs[] = {"(1;2)", "1,2)", "(1,2", "(a,b)", "", "()"};
    for (const char* text : badInputs) {
        std::istringstream in(text);
        Position p(9, 9);
        in >> p;
        CHECK(!in);
        CHECK(p == Position(9, 9));
    }
}

TEST(Position, StreamRoundTrip) {
    CHECK(testsupport::roundTrip(Position(7, 8)));
    CHECK(testsupport::roundTrip(Position(-10, 0)));
}

TEST(Position, SeveralPositionsInOneStream) {
    std::istringstream in("(1,2) (3,4) (5,6)");
    Position a;
    Position b;
    Position c;
    in >> a >> b >> c;
    CHECK(static_cast<bool>(in));
    CHECK(a == Position(1, 2) && b == Position(3, 4) && c == Position(5, 6));
}

TEST(Position, WorksAsKeyInSetAndMap) {
    std::set<Position> set{Position(2, 1), Position(1, 5), Position(1, 2), Position(1, 2)};
    CHECK_EQ(set.size(), 3);  // duplicatul dispare
    CHECK(*set.begin() == Position(1, 2));

    std::map<Position, int> visits;
    ++visits[Position(0, 5)];
    ++visits[Position(0, 5)];
    ++visits[Position(1, 0)];
    CHECK_EQ(visits.at(Position(0, 5)), 2);
    CHECK_EQ(visits.size(), 2);
}

TEST(Position, SortsLexicographically) {
    std::vector<Position> cells{Position(3, 1), Position(1, 2), Position(1, 1), Position(2, 0)};
    std::sort(cells.begin(), cells.end());
    CHECK(cells[0] == Position(1, 1));
    CHECK(cells[1] == Position(1, 2));
    CHECK(cells[2] == Position(2, 0));
    CHECK(cells[3] == Position(3, 1));
}
