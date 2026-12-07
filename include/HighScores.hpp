/**
 * @file    HighScores.hpp
 * @brief   Clasele ScoreEntry și HighScores: tabela celor mai bune scoruri.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @par Bibliotecă
 * `libpacman_highscores.a` (surse: `HighScores.cpp`, `ScoreStorage.cpp`).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <cstddef>
#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace pacman {

/**
 * @brief O intrare din tabela de scoruri: numele jucătorului și scorul obținut.
 *
 * Numele este un singur cuvânt (fără spații), ca să poată fi citit cu `operator>>`.
 *
 * @par Format text
 * `Ana 1200`
 */
struct ScoreEntry {
    std::string name;  ///< Numele jucătorului (un singur cuvânt).
    int score{0};      ///< Scorul obținut.

    /** @brief Constructor implicit: nume gol, scor 0. */
    ScoreEntry();
    /**
     * @brief Constructor cu parametri.
     * @param name  Numele jucătorului.
     * @param score Scorul.
     */
    ScoreEntry(std::string name, int score);

    /** @brief Egalitate: același nume și același scor. */
    bool operator==(const ScoreEntry& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const ScoreEntry& other) const;
};

/** @brief Scrie intrarea în formatul `nume scor`. */
std::ostream& operator<<(std::ostream& out, const ScoreEntry& entry);
/**
 * @brief Citește o intrare în formatul `nume scor`.
 * @note La citire eșuată setează `failbit` și lasă `entry` neschimbat.
 */
std::istream& operator>>(std::istream& in, ScoreEntry& entry);

/**
 * @brief Tabela celor mai bune scoruri, ordonată descrescător.
 *
 * Păstrează cel mult `capacity` intrări. La scoruri egale, intrările sunt ordonate alfabetic.
 * Tabela se poate citi și scrie prin fluxuri (fișier text) sau prin ScoreStorage (de exemplu SQLite).
 */
class HighScores {
public:
    /**
     * @brief Creează o tabelă goală.
     * @param capacity Numărul maxim de intrări (cel puțin 1).
     */
    explicit HighScores(std::size_t capacity = 5);

    /**
     * @brief Curăță un nume de jucător.
     * @param name Numele introdus.
     * @return Numele cu spațiile înlocuite prin `_`, `"Player"` dacă este gol, tăiat la 12 caractere.
     */
    static std::string sanitizeName(std::string name);

    /**
     * @brief Ar intra scorul în tabelă?
     * @return `true` dacă scorul este pozitiv și tabela nu este plină sau scorul bate ultimul loc.
     */
    bool qualifies(int score) const;

    /**
     * @brief Adaugă un scor, sortează tabela și o taie la capacitate.
     * @param name  Numele jucătorului (se curăță cu sanitizeName()).
     * @param score Scorul obținut.
     * @return `true` dacă intrarea a rămas în tabelă.
     */
    bool add(const std::string& name, int score);

    /** @brief Intrările, în ordine descrescătoare a scorului. */
    const std::vector<ScoreEntry>& entries() const { return entries_; }
    /** @brief Numărul maxim de intrări. */
    std::size_t capacity() const { return capacity_; }
    /** @brief `true` dacă tabela nu are nicio intrare. */
    bool empty() const { return entries_.empty(); }

    /** @brief Cea mai bună intrare sau `std::nullopt` dacă tabela este goală. */
    std::optional<ScoreEntry> best() const;
    /**
     * @brief Locul unui jucător în tabelă.
     * @return Locul (de la 1) al primei sale intrări sau 0 dacă nu apare.
     */
    std::size_t rankOf(const std::string& name) const;
    /** @brief Toate scorurile unui jucător, în ordinea din tabelă. */
    std::vector<ScoreEntry> forPlayer(const std::string& name) const;
    /** @brief Suma tuturor scorurilor din tabelă. */
    int total() const;

    /**
     * @brief Înlocuiește conținutul tabelei.
     *
     * Elimină intrările cu scor negativ sau fără nume, curăță numele, sortează și taie la capacitate.
     *
     * @param entries Noile intrări.
     */
    void assign(std::vector<ScoreEntry> entries);

    /** @brief Scrie tabela într-un flux, câte o intrare pe linie. */
    void save(std::ostream& out) const;
    /** @brief Citește tabela dintr-un flux (vezi assign() pentru reguli). */
    void load(std::istream& in);
    /**
     * @brief Scrie tabela într-un fișier text.
     * @return `false` dacă fișierul nu poate fi creat sau scrierea a eșuat.
     */
    bool saveToFile(const std::string& path) const;
    /**
     * @brief Citește tabela dintr-un fișier text.
     * @return `false` dacă fișierul nu poate fi deschis.
     */
    bool loadFromFile(const std::string& path);

    /** @brief Afișează tabela ca text, cu locuri, nume și scoruri aliniate. */
    void print(std::ostream& out) const;

    /** @brief Egalitate: aceeași capacitate și aceleași intrări în aceeași ordine. */
    bool operator==(const HighScores& other) const;
    /** @brief Inegalitate. */
    bool operator!=(const HighScores& other) const;

private:
    void normalize();  ///< Sortează descrescător și taie la capacitate.

    std::size_t capacity_;              ///< Numărul maxim de intrări.
    std::vector<ScoreEntry> entries_;   ///< Intrările, în ordine descrescătoare.
};

}  // namespace pacman
