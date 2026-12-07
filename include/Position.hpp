/**
 * @file    Position.hpp
 * @brief   Clasa Position: o poziție (x, y) pe grila labirintului.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_position.a` (sursa: `Position.cpp`). Depinde de `libpacman_enums.a`.
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <iosfwd>

#include "Enums.hpp"

namespace pacman {

/**
 * @brief O poziție pe grilă, dată prin coloana `x` și rândul `y`.
 *
 * Originea `(0, 0)` este colțul din stânga-sus. Pozițiile se pot compara (lexicografic: întâi `x`,
 * apoi `y`), deci pot fi folosite drept chei în `std::set` și `std::map`.
 *
 * @par Format text
 * `(3,4)`
 */
struct Position {
    int x{0};  ///< Coloana (crește spre dreapta).
    int y{0};  ///< Rândul (crește în jos).

    /** @brief Constructor implicit: poziția `(0, 0)`. */
    Position();
    /**
     * @brief Constructor cu parametri.
     * @param x Coloana.
     * @param y Rândul.
     */
    Position(int x, int y);
    /** @brief Constructor de copiere. */
    Position(const Position& other);
    /** @brief Operator de atribuire (sigur la auto-atribuire). */
    Position& operator=(const Position& other);

    /** @brief Egalitate: aceleași coordonate. */
    bool operator==(const Position& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const Position& other) const;
    /** @brief Mai mic: se compară întâi `x`, apoi `y`. */
    bool operator<(const Position& other) const;
    /** @brief Mai mare (inversul lui `<`). */
    bool operator>(const Position& other) const;
    /** @brief Mai mic sau egal. */
    bool operator<=(const Position& other) const;
    /** @brief Mai mare sau egal. */
    bool operator>=(const Position& other) const;

    /**
     * @brief Celula vecină în direcția dată.
     * @param dir Direcția de deplasare.
     * @return Poziția vecină; nu aplică tunelul (vezi Board::wrap()).
     */
    Position moved(Direction dir) const;

    /**
     * @brief Pătratul distanței euclidiene până la o altă poziție (evită radicalul).
     * @param other Cealaltă poziție.
     * @return `dx*dx + dy*dy`.
     */
    int distanceSquared(const Position& other) const;
};

/**
 * @brief Deplasarea corespunzătoare unei direcții.
 * @param dir Direcția.
 * @return `(dx, dy)`: de exemplu `(0, -1)` pentru `Up`, `(0, 0)` pentru `None`.
 */
Position directionOffset(Direction dir);

/** @brief Scrie poziția în formatul `(x,y)`. */
std::ostream& operator<<(std::ostream& out, const Position& position);
/**
 * @brief Citește o poziție în formatul `(x,y)` (spațiile sunt permise).
 * @note La format greșit setează `failbit` și lasă `position` neschimbat.
 */
std::istream& operator>>(std::istream& in, Position& position);

}  // namespace pacman
