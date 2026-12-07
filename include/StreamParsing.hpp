/**
 * @file    StreamParsing.hpp
 * @brief   Ajutoare interne pentru operatorii de intrare (`operator>>`).
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Funcțiile sunt `inline` (header-only), deci nu aparțin niciunei biblioteci și pot fi folosite
 * de toate bibliotecile de date. Ele citesc text de forma `Cuvânt cheie=valoare` și setează
 * `failbit` pe flux când formatul nu este cel așteptat.
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <algorithm>
#include <cctype>
#include <initializer_list>
#include <istream>
#include <string>

#include "Enums.hpp"

namespace pacman {

/** @brief Spațiu de nume pentru ajutoarele interne (nu fac parte din interfața publică a jocului). */
namespace detail {

/**
 * @brief Citește un cuvânt format doar din litere, după ce sare peste spații.
 * @param in   Fluxul din care se citește.
 * @param word Primește cuvântul citit (gol dacă nu există niciun cuvânt).
 * @return `true` dacă s-a citit cel puțin o literă.
 */
inline bool readWord(std::istream& in, std::string& word) {
    in >> std::ws;
    word.clear();
    while (in && std::isalpha(in.peek())) {
        word.push_back(static_cast<char>(in.get()));
    }
    return !word.empty();
}

/**
 * @brief Așteaptă un anumit caracter (după spații); dacă nu îl găsește, setează `failbit`.
 * @param in       Fluxul din care se citește.
 * @param expected Caracterul așteptat.
 * @return `true` dacă caracterul a fost găsit și consumat.
 */
inline bool expectChar(std::istream& in, char expected) {
    in >> std::ws;
    if (in.peek() == std::char_traits<char>::to_int_type(expected)) {
        in.get();
        return true;
    }
    in.setstate(std::ios::failbit);
    return false;
}

/**
 * @brief Așteaptă un anumit cuvânt-cheie; dacă nu îl găsește, setează `failbit`.
 * @param in      Fluxul din care se citește.
 * @param keyword Cuvântul așteptat (de exemplu `"Pacman"`).
 * @return `true` dacă cuvântul a fost găsit și consumat.
 */
inline bool expectKeyword(std::istream& in, const std::string& keyword) {
    std::string word;
    if (readWord(in, word) && word == keyword) {
        return true;
    }
    in.setstate(std::ios::failbit);
    return false;
}

/**
 * @brief Așteaptă un câmp de forma `nume=`.
 * @param in   Fluxul din care se citește.
 * @param name Numele câmpului.
 * @return `true` dacă numele și semnul `=` au fost găsite.
 */
inline bool field(std::istream& in, const std::string& name) {
    return expectKeyword(in, name) && expectChar(in, '=');
}

/**
 * @brief Citește un câmp întreg de forma `nume=123`.
 * @param in    Fluxul din care se citește.
 * @param name  Numele câmpului.
 * @param value Primește valoarea citită.
 * @return `true` dacă tot câmpul a fost citit.
 */
inline bool intField(std::istream& in, const std::string& name, int& value) {
    return field(in, name) && static_cast<bool>(in >> value);
}

/**
 * @brief Citește un cuvânt și îl potrivește cu numele valorilor unui enum.
 *
 * Numele unei valori se obține cu `toString(valoare)`. Dacă nu se potrivește niciuna,
 * se setează `failbit`, iar `out` rămâne neschimbat.
 *
 * @tparam E     Tipul enum.
 * @param in     Fluxul din care se citește.
 * @param out    Primește valoarea găsită.
 * @param values Valorile permise.
 * @return Fluxul `in`.
 */
template <typename E>
std::istream& readEnum(std::istream& in, E& out, std::initializer_list<E> values) {
    std::string word;
    if (!readWord(in, word)) {
        in.setstate(std::ios::failbit);
        return in;
    }
    const auto found = std::find_if(values.begin(), values.end(),
                                    [&word](E value) { return toString(value) == word; });
    if (found == values.end()) {
        in.setstate(std::ios::failbit);
        return in;
    }
    out = *found;
    return in;
}

}  // namespace detail
}  // namespace pacman
