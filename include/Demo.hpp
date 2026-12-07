/**
 * @file    Demo.hpp
 * @brief   Funcția runDemo: demonstrația afișată de `pacman --demo`.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Aplicație
 * Face parte din aplicație (se compilează direct în executabil), nu dintr-o bibliotecă de date.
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
 * @brief Afișează o demonstrație a codului: constructori, operatori, containere și algoritmi STL,
 *        fluxuri, smart pointers, biblioteci statice și SQLite.
 * @param out Fluxul în care se scrie (de exemplu `std::cout`).
 * @return Codul de ieșire al programului (0).
 */
int runDemo(std::ostream& out);

}  // namespace pacman
