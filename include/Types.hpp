/**
 * @file    Types.hpp
 * @brief   Antet de comoditate: aduce împreună toate clasele de date ale jocului.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Fiecare clasă de date are propria bibliotecă statică:
 *
 * | Antet            | Bibliotecă               | Conține                       |
 * |------------------|--------------------------|-------------------------------|
 * | `Enums.hpp`      | `libpacman_enums.a`      | enum-urile și funcțiile lor   |
 * | `Position.hpp`   | `libpacman_position.a`   | Position                      |
 * | `Pacman.hpp`     | `libpacman_pacman.a`     | Pacman                        |
 * | `Ghost.hpp`      | `libpacman_ghost.a`      | Ghost                         |
 * | `Board.hpp`      | `libpacman_board.a`      | Board                         |
 * | `Score.hpp`      | `libpacman_score.a`      | Score                         |
 * | `GameConfig.hpp` | `libpacman_config.a`     | GameConfig                    |
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include "Board.hpp"
#include "Enums.hpp"
#include "GameConfig.hpp"
#include "Ghost.hpp"
#include "Pacman.hpp"
#include "Position.hpp"
#include "Score.hpp"
