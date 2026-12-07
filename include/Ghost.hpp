/**
 * @file    Ghost.hpp
 * @brief   Clasa Ghost: o fantomă din labirint.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_ghost.a` (sursa: `Ghost.cpp`). Depinde de `libpacman_position.a` și `libpacman_enums.a`.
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
 * @brief O fantomă: tip, mod de comportament, poziție și timer de vulnerabilitate.
 *
 * Ciclul modurilor: `Scatter` <-> `Chase`; la mâncarea unei bile de putere devine `Frightened`
 * pentru un număr de tick-uri, apoi revine în `Chase`; dacă este mâncată de Pacman devine `Eaten`
 * până se întoarce în casă.
 *
 * @par Format text
 * `Ghost type=Blinky mode=Scatter pos=(1,2) spawn=(1,2) dir=None frightened=0`
 */
struct Ghost {
    GhostType type{GhostType::Blinky};     ///< Tipul fantomei (decide cum își alege ținta).
    GhostMode mode{GhostMode::Scatter};    ///< Modul curent.
    Position position{};                   ///< Poziția curentă.
    Position spawn{};                      ///< Poziția de start, în casa fantomelor.
    Direction direction{Direction::None};  ///< Direcția ultimei mișcări.
    int frightenedTicks{0};                ///< Tick-uri rămase în modul `Frightened`.

    /** @brief Constructor implicit: Blinky în modul `Scatter`, la `(0, 0)`. */
    Ghost();
    /**
     * @brief Constructor cu parametri.
     * @param type  Tipul fantomei.
     * @param spawn Poziția de start (și poziția inițială).
     */
    Ghost(GhostType type, const Position& spawn);
    /** @brief Constructor de copiere. */
    Ghost(const Ghost& other);
    /** @brief Operator de atribuire (sigur la auto-atribuire). */
    Ghost& operator=(const Ghost& other);

    /** @brief Egalitate: toate câmpurile sunt egale. */
    bool operator==(const Ghost& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const Ghost& other) const;

    /** @brief Revine la start, în modul `Scatter`, fără direcție. */
    void reset();
    /**
     * @brief Sperie fantoma: devine `Frightened` și își inversează direcția.
     * @param ticks Durata vulnerabilității, în tick-uri.
     * @note O fantomă `Eaten` nu mai poate fi speriată.
     */
    void frighten(int ticks);
    /** @brief Un tick de timp: scade timerul; când ajunge la 0, fantoma revine în `Chase`. */
    void tick();
    /** @brief Marchează fantoma ca mâncată (`Eaten`) și oprește timerul. */
    void markEaten();
    /** @brief `true` dacă fantoma este speriată și poate fi mâncată. */
    bool isVulnerable() const;
    /** @brief `true` dacă fantoma este periculoasă pentru Pacman (`Chase` sau `Scatter`). */
    bool isDangerous() const;
};

/** @brief Scrie fantoma în formatul `Ghost type=... mode=... pos=... spawn=... dir=... frightened=...`. */
std::ostream& operator<<(std::ostream& out, const Ghost& ghost);
/**
 * @brief Citește o fantomă scrisă de `operator<<`.
 * @note La format greșit setează `failbit` și lasă `ghost` neschimbat.
 */
std::istream& operator>>(std::istream& in, Ghost& ghost);

}  // namespace pacman
