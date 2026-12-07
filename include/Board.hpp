/**
 * @file    Board.hpp
 * @brief   Clasa Board: grila labirintului.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_board.a` (sursa: `Board.cpp`). Depinde de `libpacman_position.a` și `libpacman_enums.a`.
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <cstddef>
#include <iosfwd>
#include <set>
#include <vector>

#include "Enums.hpp"
#include "Position.hpp"

namespace pacman {

/**
 * @brief Grila labirintului: `width` x `height` celule de tip CellType.
 *
 * Celulele sunt păstrate liniar, rând cu rând: celula `(x, y)` are indexul `y * width + x`.
 * Copierea unei grile este profundă (două grile nu împart memorie).
 *
 * @par Format text
 * Linia `Board 5x3`, apoi 3 rânduri de câte 5 caractere (vezi toChar()).
 */
struct Board {
    int width{0};                 ///< Numărul de coloane.
    int height{0};                ///< Numărul de rânduri.
    std::vector<CellType> cells;  ///< Celulele, stocate liniar (`y * width + x`).

    /** @brief Constructor implicit: grilă goală `0 x 0`. */
    Board();
    /**
     * @brief Constructor cu parametri.
     * @param w    Numărul de coloane (valorile negative devin 0).
     * @param h    Numărul de rânduri (valorile negative devin 0).
     * @param fill Tipul cu care se umplu toate celulele.
     */
    Board(int w, int h, CellType fill = CellType::Empty);
    /** @brief Constructor de copiere (copie profundă). */
    Board(const Board& other);
    /** @brief Operator de atribuire (copie profundă, sigur la auto-atribuire). */
    Board& operator=(const Board& other);

    /** @brief Egalitate: aceleași dimensiuni și aceleași celule. */
    bool operator==(const Board& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const Board& other) const;

    /** @brief `true` dacă `(x, y)` este în interiorul grilei. */
    bool inBounds(int x, int y) const { return x >= 0 && y >= 0 && x < width && y < height; }

    /**
     * @brief Accesul la o celulă (modificabil).
     * @pre `inBounds(x, y)`; altfel comportamentul este nedefinit.
     */
    CellType& at(int x, int y) { return cells[static_cast<std::size_t>(y * width + x)]; }
    /** @brief Accesul la o celulă (doar citire). @pre `inBounds(x, y)`. */
    const CellType& at(int x, int y) const { return cells[static_cast<std::size_t>(y * width + x)]; }

    /**
     * @brief Tipul unei celule, sigur pentru coordonate oarecare.
     * @return Tipul celulei sau `CellType::Wall` dacă `(x, y)` este în afara grilei.
     */
    CellType get(int x, int y) const;

    /**
     * @brief Aplică tunelul: ieșirea pe o margine readuce poziția pe marginea opusă.
     * @param position Poziția (poate fi în afara grilei cu o celulă).
     * @return Poziția adusă în interiorul grilei.
     */
    Position wrap(const Position& position) const;

    /**
     * @brief Poate fi ocupată celula?
     * @param position         Celula verificată.
     * @param allowGhostHouse  `true` pentru fantome (pot intra în casa lor).
     * @return `false` pentru pereți, celule din afara grilei și (dacă nu este permis) casa fantomelor.
     */
    bool isWalkable(const Position& position, bool allowGhostHouse) const;

    /** @brief Numără celulele de un anumit tip. */
    int count(CellType type) const;

    /**
     * @brief Pozițiile tuturor celulelor de un anumit tip.
     * @return Mulțime ordonată (`std::set`) de poziții.
     */
    std::set<Position> positionsOf(CellType type) const;

    /**
     * @brief Celulele la care poate ajunge Pacman pornind de la `start`.
     *
     * Parcurgere în lățime (BFS) care ține cont de tunel și evită pereții și casa fantomelor.
     *
     * @param start Poziția de pornire.
     * @return Mulțimea celulelor accesibile (goală dacă `start` nu este accesibil).
     */
    std::set<Position> reachableFrom(const Position& start) const;
};

/** @brief Scrie grila: linia `Board WxH`, apoi câte un rând de caractere pe linie. */
std::ostream& operator<<(std::ostream& out, const Board& board);
/**
 * @brief Citește o grilă scrisă de `operator<<` (acceptă și sfârșit de linie Windows).
 * @note La format greșit, rânduri lipsă, simboluri necunoscute sau dimensiuni peste 1000 setează
 *       `failbit` și lasă `board` neschimbat.
 */
std::istream& operator>>(std::istream& in, Board& board);

}  // namespace pacman
