/**
 * @file    Game.hpp
 * @brief   Clasa Game: aplicația care leagă motorul, desenatorul, ascultătorul și scorurile.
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
#include <memory>
#include <string>
#include <vector>

#include "GameEngine.hpp"
#include "HighScores.hpp"
#include "Listener.hpp"
#include "Renderer.hpp"
#include "ScoreStorage.hpp"

namespace pacman {

/**
 * @brief Aplicația Pacman: ține laolaltă motorul, desenatorul, ascultătorul și tabela de scoruri.
 *
 * @par Proprietate
 * - Renderer, Listener și ScoreStorage sunt deținute prin `std::unique_ptr` (proprietate unică,
 *   polimorfism, ștergere automată);
 * - configurația este partajată cu motorul prin `std::shared_ptr`;
 * - restul se transmite prin referințe.
 *
 * Scorul unui joc se înregistrează automat la victorie, la înfrângere sau la ieșire (Command::Quit).
 */
class Game {
public:
    /**
     * @brief Creează aplicația.
     * @param renderer   Desenatorul (obligatoriu).
     * @param listener   Ascultătorul (obligatoriu).
     * @param config     Configurația partajată; `nullptr` înseamnă configurația implicită.
     * @param playerName Numele jucătorului pentru tabela de scoruri (se curăță cu HighScores::sanitizeName()).
     * @throws std::invalid_argument dacă `renderer` sau `listener` este `nullptr`.
     */
    Game(std::unique_ptr<Renderer> renderer, std::unique_ptr<Listener> listener,
         std::shared_ptr<const GameConfig> config, const std::string& playerName);

    /** @brief Nivelul încorporat, folosit când nu se poate citi un fișier de nivel. */
    static std::vector<std::string> defaultLevel();

    /** @brief Încarcă un nivel dintr-un șablon (vezi GameEngine::loadLevel()). */
    bool loadLevel(const std::vector<std::string>& layout);
    /** @brief Încarcă un nivel dintr-un flux (vezi GameEngine::loadLevel()). */
    bool loadLevel(std::istream& in);

    /**
     * @brief Stabilește unde se păstrează scorurile (fișier text, bază de date SQLite...).
     *
     * Tabela existentă se citește imediat, iar la fiecare scor care intră în top se rescrie.
     *
     * @param storage Locul de păstrare; Game preia proprietatea.
     * @return `false` dacă nu există încă nimic de citit.
     */
    bool setStorage(std::unique_ptr<ScoreStorage> storage);

    /** @brief Bucla jocului: se repetă step() până la `Quit`, apoi înregistrează scorul (finish()). */
    void run();
    /** @brief Un singur tick: citește comanda, actualizează motorul, desenează și urmărește scorul. */
    void step();
    /** @brief Înregistrează scorul unui joc întrerupt (dacă este pozitiv și nu a fost deja înregistrat). */
    void finish();

    /** @brief Motorul de joc (doar citire). */
    const GameEngine& engine() const { return engine_; }
    /** @brief Tabela de scoruri. */
    const HighScores& highScores() const { return scores_; }
    /** @brief Numele jucătorului, curățat. */
    const std::string& playerName() const { return playerName_; }

private:
    void trackResult();  ///< Înregistrează scorul când jocul se termină; resetează la un joc nou.
    void recordScore();  ///< Adaugă scorul în tabelă și îl salvează.

    std::unique_ptr<Renderer> renderer_;     ///< Desenatorul.
    std::unique_ptr<Listener> listener_;     ///< Ascultătorul.
    std::shared_ptr<const GameConfig> config_;  ///< Configurația partajată.
    GameEngine engine_;                      ///< Motorul.
    HighScores scores_;                      ///< Tabela de scoruri.
    std::string playerName_;                 ///< Numele jucătorului.
    std::unique_ptr<ScoreStorage> storage_;  ///< Locul de păstrare (poate lipsi: scorurile nu se păstrează).
    bool recorded_{false};                   ///< Scorul jocului curent a fost deja înregistrat.
};

}  // namespace pacman
