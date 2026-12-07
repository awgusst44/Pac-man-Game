/**
 * @file    Score.hpp
 * @brief   Clasa Score: scorul curent și recordul.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_score.a` (sursa: `Score.cpp`).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <iosfwd>

namespace pacman {

/**
 * @brief Scorul unui joc: valoarea curentă și cel mai bun scor obținut.
 *
 * Recordul nu este niciodată mai mic decât scorul curent. Scorurile se compară lexicografic
 * (întâi `current`, apoi `best`).
 *
 * @par Format text
 * `Score current=10 best=20`
 */
struct Score {
    int current{0};  ///< Scorul jocului curent.
    int best{0};     ///< Cel mai bun scor (recordul).

    /** @brief Constructor implicit: `0 / 0`. */
    Score();
    /**
     * @brief Constructor cu parametri.
     * @param current Scorul curent.
     * @param best    Recordul; dacă este mai mic decât `current`, devine egal cu `current`.
     */
    Score(int current, int best);
    /** @brief Constructor de copiere. */
    Score(const Score& other);
    /** @brief Operator de atribuire (sigur la auto-atribuire). */
    Score& operator=(const Score& other);

    /** @brief Egalitate: același scor curent și același record. */
    bool operator==(const Score& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const Score& other) const;
    /** @brief Mai mic: se compară întâi `current`, apoi `best`. */
    bool operator<(const Score& other) const;
    /** @brief Mai mare. */
    bool operator>(const Score& other) const;
    /** @brief Mai mic sau egal. */
    bool operator<=(const Score& other) const;
    /** @brief Mai mare sau egal. */
    bool operator>=(const Score& other) const;

    /**
     * @brief Adaugă puncte la scorul curent și actualizează recordul.
     * @param points Punctele de adăugat.
     */
    void add(int points);
    /** @brief Pune scorul curent pe 0; recordul se păstrează. */
    void reset();
};

/** @brief Scrie scorul în formatul `Score current=... best=...`. */
std::ostream& operator<<(std::ostream& out, const Score& score);
/**
 * @brief Citește un scor scris de `operator<<`.
 * @note La format greșit setează `failbit` și lasă `score` neschimbat.
 */
std::istream& operator>>(std::istream& in, Score& score);

}  // namespace pacman
