/**
 * @file    TestFramework.hpp
 * @brief   Mini-framework de teste unitare (header-only, fără dependențe externe).
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Folosire (asemănătoare cu GoogleTest):
 * @code
 * #include "TestFramework.hpp"
 *
 * TEST(Position, DefaultConstructor) {
 *     pacman::Position p;
 *     CHECK_EQ(p.x, 0);
 *     CHECK(p == pacman::Position(0, 0));
 * }
 * @endcode
 *
 * Fiecare fișier `tests/test_<nume>.cpp` devine un executabil separat (o unitate de test), legat
 * cu `tests/test_main.cpp`. Executabilul acceptă opțiunile: `--list` (afișează testele),
 * `--quiet` (afișează doar eșecurile), `--help` și un text de filtrare (de exemplu `Position.Order`).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

/// Spațiu de nume al mini-framework-ului de teste.
namespace testfw {

/// Un test înregistrat: grupul (suita), numele și funcția.
struct TestCase {
    std::string suite;  ///< Grupul din care face parte (de obicei numele clasei testate).
    std::string name;   ///< Numele testului.
    void (*body)();     ///< Corpul testului.
};

/// Lista testelor înregistrate (se completează automat, înainte de `main`).
inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

/// Înregistrează un test în registru; este folosit de macroul TEST.
struct Registrar {
    Registrar(const char* suite, const char* name, void (*body)()) {
        registry().push_back({suite, name, body});
    }
};

/// Starea curentă a rulării: contoare și mesajele eșecurilor testului curent.
struct State {
    int checks{0};                      ///< Verificări efectuate (în toate testele).
    int failedChecks{0};                ///< Verificări eșuate.
    bool currentFailed{false};          ///< Testul curent a avut cel puțin un eșec.
    std::vector<std::string> messages;  ///< Mesajele eșecurilor testului curent.
};

/// Starea globală a rulării.
inline State& state() {
    static State s;
    return s;
}

/// Aruncată de REQUIRE: oprește testul curent la prima verificare eșuată.
struct RequireFailure {};

/// Adevărat dacă `T` se poate scrie cu `operator<<`.
template <typename T, typename = void>
struct IsStreamable : std::false_type {};
template <typename T>
struct IsStreamable<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<const T&>())>>
    : std::true_type {};

/// Reprezentarea text a unei valori, pentru mesajele de eșec.
template <typename T>
std::string toText(const T& value) {
    if constexpr (std::is_same_v<T, bool>) {
        return value ? "true" : "false";
    } else if constexpr (IsStreamable<T>::value) {
        std::ostringstream out;
        out << value;
        return out.str();
    } else if constexpr (std::is_enum_v<T>) {
        return std::to_string(static_cast<long long>(value));
    } else {
        return "<fara reprezentare text>";
    }
}

/// Egalitate care compară corect și numere cu semn diferit (fără avertismente de compilator).
template <typename A, typename B>
bool equalValues(const A& a, const B& b) {
    if constexpr (std::is_integral_v<A> && std::is_integral_v<B> && !std::is_same_v<A, bool> &&
                  !std::is_same_v<B, bool>) {
        if constexpr (std::is_signed_v<A> == std::is_signed_v<B>) {
            return a == b;
        } else if constexpr (std::is_signed_v<A>) {
            return a >= 0 && static_cast<std::make_unsigned_t<A>>(a) == b;
        } else {
            return b >= 0 && a == static_cast<std::make_unsigned_t<B>>(b);
        }
    } else {
        return a == b;
    }
}

/// Notează o eroare pentru testul curent.
inline void fail(const std::string& message) {
    state().currentFailed = true;
    ++state().failedChecks;
    state().messages.push_back(message);
}

/// Înregistrează rezultatul unei verificări simple (macroul CHECK / REQUIRE).
inline bool recordCheck(bool ok, const char* macro, const char* expression, const char* file, int line) {
    ++state().checks;
    if (!ok) {
        fail(std::string(file) + ":" + std::to_string(line) + ": " + macro + "(" + expression + ") a esuat");
    }
    return ok;
}

/// Înregistrează o comparație (CHECK_EQ / CHECK_NE), cu valorile afișate la eșec.
inline bool recordCompare(bool ok, bool expectEqual, const char* left, const char* right,
                          const std::string& leftValue, const std::string& rightValue,
                          const char* file, int line) {
    ++state().checks;
    if (!ok) {
        fail(std::string(file) + ":" + std::to_string(line) + ": " + (expectEqual ? "CHECK_EQ(" : "CHECK_NE(") +
             left + ", " + right + ")\n        stanga:  " + leftValue + "\n        dreapta: " + rightValue);
    }
    return ok;
}

/// Rulează testele înregistrate; întoarce 0 dacă toate au trecut, altfel 1.
inline int run(int argc, char** argv) {
    std::string filter;
    bool listOnly = false;
    bool quiet = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--list") {
            listOnly = true;
        } else if (arg == "--quiet" || arg == "-q") {
            quiet = true;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Optiuni: --list (afiseaza testele), --quiet (doar esecurile), "
                         "<text> (ruleaza testele al caror nume contine textul, ex. Position.Order)\n";
            return 0;
        } else {
            filter = arg;
        }
    }

    int passed = 0;
    int failed = 0;
    for (const TestCase& test : registry()) {
        const std::string fullName = test.suite + "." + test.name;
        if (!filter.empty() && fullName.find(filter) == std::string::npos) {
            continue;
        }
        if (listOnly) {
            std::cout << fullName << "\n";
            continue;
        }

        state().currentFailed = false;
        state().messages.clear();
        try {
            test.body();
        } catch (const RequireFailure&) {
            // testul s-a oprit la un REQUIRE eșuat; eroarea este deja înregistrată
        } catch (const std::exception& e) {
            fail(std::string("exceptie neasteptata: ") + e.what());
        } catch (...) {
            fail("exceptie neasteptata (tip necunoscut)");
        }

        if (state().currentFailed) {
            ++failed;
            std::cout << "[ ESUAT ] " << fullName << "\n";
            for (const std::string& message : state().messages) {
                std::cout << "    " << message << "\n";
            }
        } else {
            ++passed;
            if (!quiet) {
                std::cout << "[  OK   ] " << fullName << "\n";
            }
        }
    }

    if (listOnly) {
        return 0;
    }
    std::cout << "\n" << (passed + failed) << " teste: " << passed << " trecute, " << failed
              << " esuate (" << state().checks << " verificari)\n";
    return failed == 0 ? 0 : 1;
}

}  // namespace testfw

// ---------------------------------------------------------------------------------------------
//  Macrouri
// ---------------------------------------------------------------------------------------------

/// Definește un test: `TEST(Grup, Nume) { ... }`. Se înregistrează automat.
#define TEST(suite, name)                                                                      \
    static void suite##_##name##_body();                                                       \
    static const ::testfw::Registrar suite##_##name##_registrar(#suite, #name,                 \
                                                                &suite##_##name##_body);       \
    static void suite##_##name##_body()

/// Verifică o condiție; la eșec testul continuă.
#define CHECK(condition)                                                                           \
    do {                                                                                           \
        ::testfw::recordCheck(static_cast<bool>(condition), "CHECK", #condition, __FILE__, __LINE__); \
    } while (0)

/// Verifică o condiție; la eșec testul se oprește imediat.
#define REQUIRE(condition)                                                                       \
    do {                                                                                         \
        if (!::testfw::recordCheck(static_cast<bool>(condition), "REQUIRE", #condition, __FILE__, \
                                   __LINE__)) {                                                  \
            throw ::testfw::RequireFailure{};                                                    \
        }                                                                                        \
    } while (0)

/// Verifică egalitatea a două valori (se afișează valorile la eșec).
#define CHECK_EQ(actual, expected)                                                                 \
    do {                                                                                           \
        const auto& testfwLeft = (actual);                                                         \
        const auto& testfwRight = (expected);                                                      \
        ::testfw::recordCompare(::testfw::equalValues(testfwLeft, testfwRight), true, #actual,     \
                                #expected, ::testfw::toText(testfwLeft),                           \
                                ::testfw::toText(testfwRight), __FILE__, __LINE__);                \
    } while (0)

/// Verifică inegalitatea a două valori.
#define CHECK_NE(actual, expected)                                                                 \
    do {                                                                                           \
        const auto& testfwLeft = (actual);                                                         \
        const auto& testfwRight = (expected);                                                      \
        ::testfw::recordCompare(!::testfw::equalValues(testfwLeft, testfwRight), false, #actual,   \
                                #expected, ::testfw::toText(testfwLeft),                           \
                                ::testfw::toText(testfwRight), __FILE__, __LINE__);                \
    } while (0)

/// Verifică faptul că expresia aruncă o excepție de tipul dat.
#define CHECK_THROWS_AS(expression, ExceptionType)                                               \
    do {                                                                                         \
        bool testfwThrown = false;                                                               \
        try {                                                                                    \
            expression;                                                                          \
        } catch (const ExceptionType&) {                                                         \
            testfwThrown = true;                                                                 \
        } catch (...) {                                                                          \
        }                                                                                        \
        ::testfw::recordCheck(testfwThrown, "CHECK_THROWS_AS", #expression ", " #ExceptionType,   \
                              __FILE__, __LINE__);                                               \
    } while (0)
