/**
 * @file    test_pacman.cpp
 * @brief   Teste unitare pentru clasa Pacman (biblioteca pacman_pacman).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <sstream>

#include "Pacman.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;

TEST(Pacman, DefaultConstructor) {
    const Pacman p;
    CHECK(p.position == Position());
    CHECK(p.spawn == Position());
    CHECK_EQ(p.direction, Direction::None);
    CHECK_EQ(p.nextDirection, Direction::None);
    CHECK_EQ(p.lives, 3);
}

TEST(Pacman, ParameterConstructorSetsSpawnAndPosition) {
    const Pacman p(Position(5, 6), 2);
    CHECK(p.position == Position(5, 6));
    CHECK(p.spawn == Position(5, 6));
    CHECK_EQ(p.lives, 2);
    CHECK_EQ(p.direction, Direction::None);
}

TEST(Pacman, ParameterConstructorDefaultsToThreeLives) {
    CHECK_EQ(Pacman(Position(1, 1)).lives, 3);
}

TEST(Pacman, NegativeLivesBecomeZero) {
    const Pacman p(Position(1, 1), -4);
    CHECK_EQ(p.lives, 0);
    CHECK(!p.isAlive());
}

TEST(Pacman, CopyConstructorIsIndependent) {
    Pacman original(Position(2, 2), 3);
    Pacman copy(original);
    CHECK(copy == original);
    copy.loseLife();
    CHECK_EQ(copy.lives, 2);
    CHECK_EQ(original.lives, 3);
}

TEST(Pacman, AssignmentCopiesAllFields) {
    Pacman a(Position(3, 3), 1);
    a.direction = Direction::Left;
    a.nextDirection = Direction::Up;
    Pacman b;
    b = a;
    CHECK(b == a);
    Pacman& alias = b;
    b = alias;  // auto-atribuire
    CHECK(b == a);
}

TEST(Pacman, EqualityComparesEveryField) {
    const Pacman base(Position(1, 1), 3);
    Pacman other(base);
    CHECK(other == base);
    other.lives = 2;
    CHECK(other != base);
    other = base;
    other.position = Position(2, 1);
    CHECK(other != base);
    other = base;
    other.requestDirection(Direction::Down);
    CHECK(other != base);
}

TEST(Pacman, RequestDirectionStoresNextDirection) {
    Pacman p;
    p.requestDirection(Direction::Right);
    CHECK_EQ(p.nextDirection, Direction::Right);
    CHECK_EQ(p.direction, Direction::None);  // se aplică de motor, nu aici
}

TEST(Pacman, LoseLifeStopsAtZero) {
    Pacman p(Position(), 2);
    CHECK(p.isAlive());
    p.loseLife();
    CHECK_EQ(p.lives, 1);
    CHECK(p.isAlive());
    p.loseLife();
    CHECK_EQ(p.lives, 0);
    CHECK(!p.isAlive());
    p.loseLife();
    CHECK_EQ(p.lives, 0);  // nu scade sub 0
}

TEST(Pacman, RespawnKeepsLives) {
    Pacman p(Position(4, 4), 3);
    p.position = Position(9, 9);
    p.direction = Direction::Left;
    p.nextDirection = Direction::Up;
    p.loseLife();
    p.respawn();
    CHECK(p.position == Position(4, 4));
    CHECK_EQ(p.direction, Direction::None);
    CHECK_EQ(p.nextDirection, Direction::None);
    CHECK_EQ(p.lives, 2);
}

TEST(Pacman, ResetRestoresLivesAndPosition) {
    Pacman p(Position(4, 4), 1);
    p.position = Position(8, 8);
    p.loseLife();
    p.reset(5);
    CHECK_EQ(p.lives, 5);
    CHECK(p.position == Position(4, 4));
}

TEST(Pacman, StreamOutputFormat) {
    Pacman p(Position(4, 5), 2);
    p.direction = Direction::Left;
    p.nextDirection = Direction::Up;
    std::ostringstream out;
    out << p;
    CHECK_EQ(out.str(), std::string("Pacman pos=(4,5) spawn=(4,5) dir=Left next=Up lives=2"));
}

TEST(Pacman, StreamRoundTrip) {
    Pacman p(Position(4, 5), 2);
    p.position = Position(7, 1);
    p.direction = Direction::Down;
    CHECK(testsupport::roundTrip(p));
}

TEST(Pacman, StreamInputRejectsBadFormatAndKeepsObject) {
    const char* badInputs[] = {
        "Pacman pos=(1,1) spawn=(1,1) dir=Nowhere next=Up lives=3",  // direcție necunoscută
        "Ghost pos=(1,1) spawn=(1,1) dir=Up next=Up lives=3",        // cuvânt-cheie greșit
        "Pacman pos=(1,1) spawn=(1,1) dir=Up next=Up",               // lipsește câmpul lives
        "Pacman pos=(1;1) spawn=(1,1) dir=Up next=Up lives=3",       // poziție greșită
        ""};
    for (const char* text : badInputs) {
        std::istringstream in(text);
        Pacman p(Position(2, 2), 3);
        in >> p;
        CHECK(!in);
        CHECK(p == Pacman(Position(2, 2), 3));
    }
}
