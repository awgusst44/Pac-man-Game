/**
 * @file    SqliteScoreStorage.hpp
 * @brief   Clasa SqliteScoreStorage: păstrarea scorurilor într-o bază de date SQLite.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Folosește biblioteca externă SQLite3. Headerul nu include `<sqlite3.h>`: detaliile bibliotecii
 * sunt ascunse în implementare (idiomul *pimpl*), deci doar `SqliteScoreStorage.cpp` are nevoie
 * de SQLite la compilare.
 *
 * @par Bibliotecă
 * `libpacman_sqlite.a` (sursa: `SqliteScoreStorage.cpp`); se leagă cu `-lsqlite3`.
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <memory>
#include <string>

#include "ScoreStorage.hpp"

namespace pacman {

/**
 * @brief Păstrează scorurile într-o bază de date SQLite.
 *
 * Tabelul `scores(id, name, score, played_at)` este creat automat. Citirea folosește
 * `SELECT ... ORDER BY score DESC LIMIT ?`, iar scrierea se face într-o tranzacție.
 * Resursele SQLite se eliberează automat (RAII).
 */
class SqliteScoreStorage : public ScoreStorage {
public:
    /**
     * @brief Deschide (sau creează) baza de date și tabelul `scores`.
     * @param path Calea fișierului; `":memory:"` creează o bază de date temporară, doar în memorie.
     * @note La eșec nu se aruncă excepții: vezi isOpen() și lastError().
     */
    explicit SqliteScoreStorage(const std::string& path);
    /** @brief Închide baza de date. */
    ~SqliteScoreStorage() override;

    /** @brief Copierea este interzisă (obiectul deține o conexiune la baza de date). */
    SqliteScoreStorage(const SqliteScoreStorage&) = delete;
    /** @brief Atribuirea este interzisă. */
    SqliteScoreStorage& operator=(const SqliteScoreStorage&) = delete;

    /** @brief `true` dacă baza de date a fost deschisă cu succes. */
    bool isOpen() const;
    /** @brief Ultimul mesaj de eroare SQLite (gol dacă nu a fost nicio eroare). */
    std::string lastError() const;

    /**
     * @brief Citește cele mai bune scoruri (cel mult `scores.capacity()`).
     * @return `false` dacă baza de date nu este deschisă sau interogarea eșuează.
     */
    bool load(HighScores& scores) override;
    /**
     * @brief Înlocuiește conținutul tabelului cu intrările date, într-o singură tranzacție.
     * @return `false` dacă baza de date nu este deschisă sau scrierea eșuează (tranzacția se anulează).
     */
    bool save(const HighScores& scores) override;
    /** @brief Întoarce `"SQLite: "` urmat de calea bazei de date. */
    std::string description() const override;

    /** @brief Versiunea bibliotecii SQLite folosite (de exemplu `"3.45.1"`). */
    static std::string libraryVersion();

private:
    struct Impl;                  ///< Detaliile SQLite, ascunse în fișierul `.cpp`.
    std::unique_ptr<Impl> impl_;  ///< Conexiunea și starea internă.
};

}  // namespace pacman
