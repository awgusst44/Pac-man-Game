/**
 * @file    ScoreStorage.hpp
 * @brief   Interfața ScoreStorage și varianta TextScoreStorage: păstrarea scorurilor.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Jocul depinde doar de interfața abstractă ScoreStorage, nu de un format anume:
 * - TextScoreStorage    - fișier text (aici);
 * - SqliteScoreStorage  - bază de date SQLite (vezi `SqliteScoreStorage.hpp`).
 *
 * @par Bibliotecă
 * `libpacman_highscores.a` (sursa: `ScoreStorage.cpp`).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <string>

#include "HighScores.hpp"

namespace pacman {

/**
 * @brief Interfață abstractă pentru păstrarea tabelei de scoruri.
 *
 * Clasele derivate decid unde și cum se păstrează datele (fișier, bază de date...).
 */
class ScoreStorage {
public:
    /** @brief Destructor virtual: obiectele se pot șterge prin `ScoreStorage*` / `unique_ptr`. */
    virtual ~ScoreStorage() = default;

    /**
     * @brief Citește tabela din locul de păstrare.
     * @param scores Primește intrările citite.
     * @return `false` dacă sursa nu există sau nu poate fi citită.
     */
    virtual bool load(HighScores& scores) = 0;

    /**
     * @brief Scrie tabela în locul de păstrare.
     * @param scores Tabela de salvat.
     * @return `false` dacă scrierea a eșuat.
     */
    virtual bool save(const HighScores& scores) = 0;

    /** @brief Descriere scurtă pentru afișare (de exemplu `"text: highscores.txt"`). */
    virtual std::string description() const = 0;
};

/**
 * @brief Păstrează scorurile într-un fișier text, câte o intrare pe linie (`Ana 1200`).
 */
class TextScoreStorage : public ScoreStorage {
public:
    /**
     * @brief Creează obiectul pentru un fișier anume (fișierul nu este deschis încă).
     * @param path Calea fișierului.
     */
    explicit TextScoreStorage(std::string path);

    /** @copydoc ScoreStorage::load */
    bool load(HighScores& scores) override;
    /** @copydoc ScoreStorage::save */
    bool save(const HighScores& scores) override;
    /** @brief Întoarce `"text: "` urmat de calea fișierului. */
    std::string description() const override;

private:
    std::string path_;  ///< Calea fișierului.
};

}  // namespace pacman
