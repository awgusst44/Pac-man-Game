/**
 * @file    test_score.cpp
 * @brief   Teste unitare pentru clasa Score (biblioteca pacman_score).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#include <sstream>

#include "Score.hpp"
#include "TestFramework.hpp"
#include "TestSupport.hpp"

using namespace pacman;

TEST(Score, DefaultConstructorIsZero) {
    const Score s;
    CHECK_EQ(s.current, 0);
    CHECK_EQ(s.best, 0);
}

TEST(Score, ParameterConstructor) {
    const Score s(10, 50);
    CHECK_EQ(s.current, 10);
    CHECK_EQ(s.best, 50);
}

TEST(Score, BestCannotBeBelowCurrent) {
    const Score s(100, 20);
    CHECK_EQ(s.current, 100);
    CHECK_EQ(s.best, 100);
}

TEST(Score, CopyConstructorAndAssignment) {
    const Score original(40, 90);
    Score copy(original);
    CHECK(copy == original);
    Score assigned;
    assigned = original;
    CHECK(assigned == original);
    Score& alias = assigned;
    assigned = alias;  // auto-atribuire
    CHECK(assigned == original);
}

TEST(Score, AddAccumulatesAndUpdatesBest) {
    Score s;
    s.add(10);
    s.add(15);
    CHECK_EQ(s.current, 25);
    CHECK_EQ(s.best, 25);
}

TEST(Score, ResetKeepsBest) {
    Score s;
    s.add(120);
    s.reset();
    CHECK_EQ(s.current, 0);
    CHECK_EQ(s.best, 120);
    s.add(30);
    CHECK_EQ(s.best, 120);  // recordul nu scade
}

TEST(Score, Equality) {
    CHECK(Score(1, 2) == Score(1, 2));
    CHECK(Score(1, 2) != Score(1, 3));
    CHECK(Score(1, 2) != Score(2, 2));
}

TEST(Score, OrderingComparesCurrentThenBest) {
    CHECK(Score(100, 500) > Score(50, 500));
    CHECK(Score(50, 500) < Score(50, 600));
    CHECK(Score(50, 500) <= Score(50, 500));
    CHECK(Score(60, 500) >= Score(50, 900));  // întâi scorul curent
    CHECK(!(Score(50, 500) < Score(50, 500)));
}

TEST(Score, StreamOutputFormat) {
    std::ostringstream out;
    out << Score(10, 20);
    CHECK_EQ(out.str(), std::string("Score current=10 best=20"));
}

TEST(Score, StreamRoundTrip) {
    CHECK(testsupport::roundTrip(Score(120, 450)));
}

TEST(Score, StreamInputRejectsBadFormatAndKeepsObject) {
    const char* badInputs[] = {"Score current=abc best=2", "Score current=1", "Points current=1 best=2", ""};
    for (const char* text : badInputs) {
        std::istringstream in(text);
        Score s(1, 2);
        in >> s;
        CHECK(!in);
        CHECK(s == Score(1, 2));
    }
}
