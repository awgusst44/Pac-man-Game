/**
 * @file    Pacman.hpp
 * @brief   Clasa Pacman: personajul controlat de jucător.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_pacman.a` (sursa: `Pacman.cpp`). Depinde de `libpacman_position.a` și `libpacman_enums.a`.
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <iosfwd>

#include "Enums.hpp"
#include "Position.hpp"

namespace pacman {

/**
 * @brief Personajul principal: poziție, direcție și vieți.
 *
 * Jucătorul cere o direcție (`nextDirection`); motorul o aplică imediat ce celula din acea
 * direcție este liberă, altfel Pacman continuă în direcția curentă (`direction`).
 *
 * @par Format text
 * `Pacman pos=(1,2) spawn=(1,2) dir=Left next=Up lives=3`
 */
struct Pacman {
    Position position{};                       ///< Poziția curentă.
    Position spawn{};                          ///< Poziția de start (unde revine după ce pierde o viață).
    Direction direction{Direction::None};      ///< Direcția în care se mișcă acum.
    Direction nextDirection{Direction::None};  ///< Direcția cerută de jucător.
    int lives{3};                              ///< Viețile rămase.

    /** @brief Constructor implicit: poziția `(0, 0)`, 3 vieți, fără direcție. */
    Pacman();
    /**
     * @brief Constructor cu parametri.
     * @param spawn Poziția de start (și poziția inițială).
     * @param lives Numărul de vieți; valorile negative devin 0.
     */
    explicit Pacman(const Position& spawn, int lives = 3);
    /** @brief Constructor de copiere. */
    Pacman(const Pacman& other);
    /** @brief Operator de atribuire (sigur la auto-atribuire). */
    Pacman& operator=(const Pacman& other);

    /** @brief Egalitate: toate câmpurile sunt egale. */
    bool operator==(const Pacman& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const Pacman& other) const;

    /**
     * @brief Pregătește Pacman pentru un joc nou.
     * @param initialLives Numărul de vieți cu care începe.
     */
    void reset(int initialLives);
    /** @brief Revine la poziția de start și oprește mișcarea; viețile se păstrează. */
    void respawn();
    /** @brief Reține direcția cerută de jucător (se aplică la următoarea mișcare posibilă). */
    void requestDirection(Direction dir);
    /** @brief Pierde o viață (viețile nu coboară sub 0). */
    void loseLife();
    /** @brief `true` dacă mai are cel puțin o viață. */
    bool isAlive() const;
};

/** @brief Scrie Pacman în formatul `Pacman pos=... spawn=... dir=... next=... lives=...`. */
std::ostream& operator<<(std::ostream& out, const Pacman& pacman);
/**
 * @brief Citește un Pacman scris de `operator<<`.
 * @note La format greșit setează `failbit` și lasă `pacman` neschimbat.
 */
std::istream& operator>>(std::istream& in, Pacman& pacman);

}  // namespace pacman
