/**
 * @file    Listener.hpp
 * @brief   Clasa abstractă Listener și implementarea ConsoleListener: citirea comenzilor.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Ascultătorul traduce intrarea (tastatură) în comenzi abstracte (Command), ca motorul să nu
 * depindă de dispozitivul de intrare.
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

#include <map>

#include "Types.hpp"

namespace pacman {

/**
 * @brief Interfață abstractă pentru citirea comenzilor jucătorului.
 */
class Listener {
public:
    /** @brief Destructor virtual. */
    virtual ~Listener() = default;

    /**
     * @brief Întoarce comanda curentă, fără să blocheze.
     * @return Ultima comandă dată de la apelul precedent sau `Command::None` dacă nu s-a apăsat nimic.
     */
    virtual Command poll() = 0;
};

/**
 * @brief Citește tastatura din consolă: `W` `A` `S` `D` sau săgeți (mișcare), `P` (pauză), `Q` (ieșire).
 *
 * Tastele sunt păstrate în tabele `std::map` (tastă -> comandă). Pe Windows se folosește
 * `_kbhit` / `_getch`, pe Linux terminalul este trecut în mod fără buffer (`termios`) și citit fără blocare.
 */
class ConsoleListener : public Listener {
public:
    /** @brief Construiește tabelele de taste; pe Linux/MSYS2 trece terminalul în mod fără buffer. */
    ConsoleListener();
    /** @brief Readuce terminalul la setările inițiale. */
    ~ConsoleListener() override;
    /** @brief Copierea este interzisă (obiectul modifică setările terminalului). */
    ConsoleListener(const ConsoleListener&) = delete;
    /** @brief Atribuirea este interzisă. */
    ConsoleListener& operator=(const ConsoleListener&) = delete;

    /** @copydoc Listener::poll */
    Command poll() override;

private:
    Command translate(int key) const;        ///< Comanda unei taste normale (nu face diferența între litere mari și mici).
    Command translateArrow(int code) const;  ///< Comanda unei taste speciale (săgeți).

    bool rawModeActive_{false};      ///< Terminalul a fost trecut în mod fără buffer.
    std::map<int, Command> keys_;    ///< Tastă normală -> comandă.
    std::map<int, Command> arrows_;  ///< Cod de săgeată -> comandă.
};

}  // namespace pacman
