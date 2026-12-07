/**
 * @file    GameConfig.hpp
 * @brief   Clasa GameConfig: parametrii de joc.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_config.a` (sursa: `GameConfig.cpp`).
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
 * @brief Parametrii care reglează jocul: vieți, puncte, durate și viteze.
 *
 * Un obiect GameConfig este partajat între mai multe componente prin
 * `std::shared_ptr<const GameConfig>` (nu se copiază).
 *
 * @par Format text
 * `GameConfig lives=3 frightened=40 dot=10 pellet=50 ghost=200 scatter=30 chase=80 divider=2 tick=120`
 */
struct GameConfig {
    int initialLives{3};         ///< Viețile cu care începe jucătorul.
    int frightenedDuration{40};  ///< Cât timp (în tick-uri) rămân fantomele speriate.
    int dotPoints{10};           ///< Punctele pentru un punct mâncat.
    int powerPelletPoints{50};   ///< Punctele pentru o bilă de putere.
    int ghostPoints{200};        ///< Punctele pentru o fantomă mâncată.
    int scatterTicks{30};        ///< Durata fazei de retragere a fantomelor.
    int chaseTicks{80};          ///< Durata fazei de urmărire.
    int ghostSpeedDivider{2};    ///< Fantomele se mișcă o dată la N tick-uri.
    int tickMillis{120};         ///< Durata unui tick, în milisecunde.

    /** @brief Constructor implicit: valorile din documentația câmpurilor. */
    GameConfig();
    /**
     * @brief Constructor cu parametri (restul câmpurilor rămân la valorile implicite).
     * @param initialLives       Vieți inițiale.
     * @param frightenedDuration Durata vulnerabilității fantomelor.
     * @param dotPoints          Puncte pentru un punct.
     * @param powerPelletPoints  Puncte pentru o bilă de putere.
     * @param ghostPoints        Puncte pentru o fantomă.
     */
    GameConfig(int initialLives, int frightenedDuration, int dotPoints, int powerPelletPoints,
               int ghostPoints);
    /** @brief Constructor de copiere. */
    GameConfig(const GameConfig& other);
    /** @brief Operator de atribuire (sigur la auto-atribuire). */
    GameConfig& operator=(const GameConfig& other);

    /** @brief Egalitate: toate câmpurile sunt egale. */
    bool operator==(const GameConfig& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const GameConfig& other) const;

    /**
     * @brief Verifică dacă valorile au sens.
     * @return `true` dacă vieți, durate și viteze sunt pozitive, iar punctele nenegative.
     */
    bool isValid() const;
};

/** @brief Scrie configurația în formatul `GameConfig lives=... frightened=... ... tick=...`. */
std::ostream& operator<<(std::ostream& out, const GameConfig& config);
/**
 * @brief Citește o configurație scrisă de `operator<<`.
 * @note La format greșit setează `failbit` și lasă `config` neschimbat.
 */
std::istream& operator>>(std::istream& in, GameConfig& config);

}  // namespace pacman
