/**
 * @file    Renderer.hpp
 * @brief   Clasa abstractă Renderer și implementarea ConsoleRenderer: desenarea jocului.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Renderer fixează ordinea desenării (șablon de metodă), iar clasele derivate decid doar cum se
 * desenează fiecare element (consolă, fereastră grafică, un test care înregistrează apelurile...).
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

#include <string>
#include <vector>

#include "GameEngine.hpp"

namespace pacman {

/**
 * @brief Clasă de bază **abstractă** pentru redarea obiectelor de joc.
 *
 * Nu poate fi instanțiată: conține funcții virtuale pure pe care fiecare desenator concret trebuie
 * să le implementeze. Metoda render() fixează ordinea: tabla, fantomele, Pacman (deasupra), bara de
 * stare și mesajul. Un desenator reprezintă o resursă (ecran, fereastră), deci nu se copiază.
 */
class Renderer {
public:
    /** @brief Constructor implicit. */
    Renderer() = default;
    /** @brief Destructor virtual: ștergere sigură prin `Renderer*` sau `std::unique_ptr<Renderer>`. */
    virtual ~Renderer() = default;

    /** @brief Copierea este interzisă. */
    Renderer(const Renderer&) = delete;
    /** @brief Atribuirea este interzisă. */
    Renderer& operator=(const Renderer&) = delete;

    /** @brief Pregătește ieșirea (de exemplu golește ecranul și ascunde cursorul). */
    virtual void init() = 0;
    /** @brief Eliberează ieșirea (de exemplu readuce cursorul). */
    virtual void shutdown() = 0;

    /**
     * @brief Desenează un cadru complet din starea motorului (doar citire).
     *
     * Apelează în ordine: beginFrame(), drawBoard(), drawGhost() pentru fiecare fantomă,
     * drawPacman(), drawHud(), drawStatus(), endFrame().
     *
     * @param engine Motorul al cărui stare se desenează.
     */
    void render(const GameEngine& engine);

protected:
    /** @brief Începe un cadru nou. */
    virtual void beginFrame() = 0;
    /** @brief Desenează labirintul. */
    virtual void drawBoard(const Board& board) = 0;
    /** @brief Desenează Pacman. */
    virtual void drawPacman(const Pacman& pacman) = 0;
    /** @brief Desenează o fantomă. */
    virtual void drawGhost(const Ghost& ghost) = 0;
    /**
     * @brief Desenează bara de stare.
     * @param score          Scorul curent și recordul.
     * @param lives          Viețile rămase.
     * @param dotsRemaining  Punctele rămase.
     */
    virtual void drawHud(const Score& score, int lives, int dotsRemaining) = 0;
    /**
     * @brief Desenează mesajul corespunzător stării jocului (instrucțiuni, pauză, victorie...).
     * @param state Starea jocului.
     * @param score Scorul (afișat la final).
     */
    virtual void drawStatus(GameState state, const Score& score) = 0;
    /** @brief Termină cadrul și îl afișează. */
    virtual void endFrame() = 0;
};

/**
 * @brief Desenator concret: afișează jocul în consolă, cu caractere ASCII și culori ANSI.
 *
 * Construiește întâi tot cadrul într-un tampon și îl scrie dintr-o singură dată, ca să nu pâlpâie.
 */
class ConsoleRenderer : public Renderer {
public:
    /** @brief Activează culorile ANSI (pe Windows), ascunde cursorul și golește ecranul. */
    void init() override;
    /** @brief Readuce culorile și cursorul. */
    void shutdown() override;

private:
    /** @copydoc Renderer::beginFrame */
    void beginFrame() override;
    /** @copydoc Renderer::drawBoard */
    void drawBoard(const Board& board) override;
    /** @copydoc Renderer::drawPacman */
    void drawPacman(const Pacman& pacman) override;
    /** @copydoc Renderer::drawGhost */
    void drawGhost(const Ghost& ghost) override;
    /** @copydoc Renderer::drawHud */
    void drawHud(const Score& score, int lives, int dotsRemaining) override;
    /** @copydoc Renderer::drawStatus */
    void drawStatus(GameState state, const Score& score) override;
    /** @copydoc Renderer::endFrame */
    void endFrame() override;

    void clearScreen();  ///< Golește ecranul.
    /** @brief Pune un simbol (cu culoare) într-o celulă a tamponului; ignoră pozițiile din afara grilei. */
    void put(const Position& position, const std::string& symbol);

    int width_{0};                    ///< Lățimea grilei desenate.
    int height_{0};                   ///< Înălțimea grilei desenate.
    std::vector<std::string> cells_;  ///< Simbolul (cu culoare) pentru fiecare celulă.
    std::string hud_;                 ///< Linia cu scorul și viețile.
    std::string status_;              ///< Mesajul de stare.
};

}  // namespace pacman
