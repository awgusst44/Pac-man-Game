/**
 * @file    GameEngine.hpp
 * @brief   Clasa GameEngine: motorul jocului (logica, fără desenare și fără intrare).
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Motorul ține starea jocului (labirint, Pacman, fantome, scor) și o actualizează la fiecare
 * tick. Nu știe nimic despre ecran sau tastatură: comenzile vin de la un Listener, iar starea
 * este afișată de un Renderer, care o citește prin metode `const`.
 *
 * @par Aplicație
 * Aplicația propriu-zisă (nu o bibliotecă de date); se compilează direct în executabil.
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <iosfwd>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Types.hpp"

namespace pacman {

/**
 * @brief Motorul jocului Pacman.
 *
 * @par Reguli implementate
 * - Pacman mănâncă puncte (`dotPoints`) și bile de putere (`powerPelletPoints`); după o bilă,
 *   fantomele devin speriate și pot fi mâncate (`ghostPoints`).
 * - Atingerea unei fantome periculoase costă o viață; la 0 vieți jocul este pierdut.
 * - Când toate punctele sunt mâncate, jocul este câștigat.
 * - Marginile deschise ale labirintului sunt tunele.
 *
 * @par Exemplu
 * @code
 * pacman::GameEngine engine;
 * engine.loadLevel({"#####", "#P..#", "#####"});
 * engine.handleCommand(pacman::Command::MoveRight);
 * engine.update();
 * @endcode
 */
class GameEngine {
public:
    /**
     * @brief Creează motorul cu o copie a configurației.
     * @param config Parametrii jocului; dacă nu sunt valizi (GameConfig::isValid()), se folosesc cei implicit.
     */
    explicit GameEngine(const GameConfig& config = GameConfig{});

    /**
     * @brief Creează motorul cu o configurație partajată (fără copiere).
     * @param config Configurația partajată; `nullptr` sau valori invalide duc la configurația implicită.
     */
    explicit GameEngine(std::shared_ptr<const GameConfig> config);

    /**
     * @brief Încarcă un nivel dintr-un șablon text.
     *
     * Simboluri: `#` perete, `.` punct, `o` bilă de putere, `P` Pacman, `G` fantomă (în casa
     * fantomelor), `-` casa fantomelor, spațiu = gol.
     *
     * @param layout Rândurile nivelului (toate de aceeași lungime).
     * @return `false` (fără a modifica jocul) dacă șablonul este gol, are rânduri de lungimi diferite,
     *         simboluri necunoscute, nu are exact un `P` sau dacă nu toate punctele pot fi mâncate.
     */
    bool loadLevel(const std::vector<std::string>& layout);

    /**
     * @brief Citește nivelul dintr-un flux (fișier, `std::stringstream`...).
     *
     * Rândurile care încep cu `;` sunt comentarii, rândurile goale de la început și sfârșit se
     * ignoră, iar rândurile mai scurte se completează cu spații.
     *
     * @param in Fluxul din care se citește.
     * @return Rezultatul lui loadLevel(const std::vector<std::string>&).
     */
    bool loadLevel(std::istream& in);

    /** @brief Pornește jocul (`Menu` -> `Running`). */
    void start();
    /** @brief Reîncarcă nivelul curent: scor 0, viețile inițiale, jocul în starea `Menu`. */
    void reset();

    /**
     * @brief Procesează o comandă de la ascultător.
     *
     * În `Menu` și după victorie/înfrângere, o comandă de mișcare pornește (sau repornește) jocul;
     * în `Running` setează direcția cerută sau pune pauză; în `Paused` comanda `Pause` reia jocul;
     * `Quit` setează cererea de ieșire în orice stare.
     *
     * @param command Comanda primită.
     */
    void handleCommand(Command command);

    /**
     * @brief Un pas de simulare: mută Pacman, apoi (la fiecare al N-lea tick) fantomele, verifică
     *        coliziunile și actualizează scorul. Nu face nimic dacă jocul nu este în starea `Running`.
     */
    void update();

    /** @brief Starea curentă a jocului. */
    GameState state() const { return state_; }
    /** @brief Configurația folosită. */
    const GameConfig& config() const { return *config_; }
    /** @brief Labirintul (punctele mâncate dispar din el). */
    const Board& board() const { return board_; }
    /** @brief Pacman. */
    const Pacman& pacman() const { return pacman_; }
    /** @brief Fantomele. */
    const std::vector<Ghost>& ghosts() const { return ghosts_; }
    /** @brief Scorul curent și recordul. */
    const Score& score() const { return score_; }
    /** @brief Câte puncte și bile au mai rămas de mâncat. */
    int dotsRemaining() const { return dotsRemaining_; }
    /** @brief `true` dacă jocul este în starea `Running`. */
    bool isRunning() const { return state_ == GameState::Running; }
    /** @brief `true` dacă jucătorul a cerut ieșirea (`Command::Quit`). */
    bool quitRequested() const { return quit_; }

private:
    void movePacman();                       ///< Aplică direcția cerută și mută Pacman.
    void moveGhosts();                       ///< Mută fantomele.
    void updateGhostModes();                 ///< Alternează `Scatter` / `Chase`.
    void checkCollisions();                  ///< Pacman atinge o fantomă: mănâncă sau pierde o viață.
    void eatAt(const Position& position);    ///< Mănâncă punctul sau bila din celulă.
    void loseLife();                         ///< Scade o viață și repune personajele la start.

    /** @brief Poate Pacman să facă un pas din `from` în direcția `dir`? */
    bool canMove(const Position& from, Direction dir) const;
    /** @brief Poate fantoma să facă un pas în direcția `dir`? (nu reintră în casă decât dacă e `Eaten`) */
    bool canGhostMove(const Ghost& ghost, Direction dir) const;
    /** @brief Celula de după un pas, ținând cont de tunel. */
    Position step(const Position& from, Direction dir) const;

    /** @brief Direcția aleasă de o fantomă (țintă, la întâmplare sau cel mai scurt drum). */
    Direction chooseDirection(const Ghost& ghost);
    /** @brief Prima direcție de pe cel mai scurt drum spre `target` (parcurgere în lățime). */
    Direction bfsDirection(const Ghost& ghost, const Position& target) const;
    /** @brief Ținta unei fantome, în funcție de tip și de mod. */
    Position ghostTarget(const Ghost& ghost) const;
    /** @brief Colțul spre care se retrage o fantomă în modul `Scatter`. */
    Position scatterCorner(GhostType type) const;

    std::shared_ptr<const GameConfig> config_;  ///< Configurația (partajată).
    GameState state_{GameState::Menu};          ///< Starea jocului.
    Board board_;                               ///< Labirintul.
    Pacman pacman_;                             ///< Pacman.
    std::vector<Ghost> ghosts_;                 ///< Fantomele.
    Score score_;                               ///< Scorul.
    std::vector<std::string> layout_;           ///< Nivelul încărcat, pentru reset().
    int dotsRemaining_{0};                      ///< Puncte rămase.
    int tick_{0};                               ///< Numărul de tick-uri de la începutul jocului.
    bool quit_{false};                          ///< S-a cerut ieșirea.
    std::mt19937 rng_;                          ///< Generator pentru fantomele speriate.
};

/**
 * @brief Scrie starea curentă în formatul nivelului: `P` Pacman, `G` fantome, restul simbolurile celulelor.
 *
 * Imediat după loadLevel(), rezultatul coincide cu șablonul încărcat.
 */
std::ostream& operator<<(std::ostream& out, const GameEngine& engine);

}  // namespace pacman
