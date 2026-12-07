/**
 * @file    Enums.hpp
 * @brief   Enum-urile jocului și funcțiile lor ajutătoare.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * Conține tipurile enumerate folosite în tot proiectul (direcții, celule, stări, fantome, comenzi),
 * conversiile lor în text și operatorii de intrare/ieșire.
 *
 * @par Bibliotecă
 * `libpacman_enums.a` (sursa: `Enums.cpp`).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 * @copyright Cod educațional, folosit în cadrul laboratorului.
 */
#pragma once

#include <iosfwd>
#include <string>

namespace pacman {

/** @brief Direcția de deplasare pe grilă. */
enum class Direction {
    None,   ///< Nicio direcție (obiectul stă pe loc).
    Up,     ///< În sus (y scade).
    Down,   ///< În jos (y crește).
    Left,   ///< La stânga (x scade).
    Right   ///< La dreapta (x crește).
};

/** @brief Tipul unei celule din labirint. */
enum class CellType {
    Empty,        ///< Celulă goală, pe care se poate merge.
    Wall,         ///< Perete: nimeni nu poate intra.
    Dot,          ///< Punct de mâncat (aduce puncte).
    PowerPellet,  ///< Bilă de putere: sperie fantomele.
    GhostHouse    ///< Casa fantomelor: Pacman nu poate intra.
};

/** @brief Starea generală a jocului. */
enum class GameState {
    Menu,     ///< Jocul a fost încărcat, dar nu a început.
    Running,  ///< Jocul se desfășoară.
    Paused,   ///< Jocul este oprit temporar.
    Won,      ///< Toate punctele au fost mâncate.
    Lost      ///< Pacman a pierdut toate viețile.
};

/** @brief Tipul unei fantome; fiecare are alt comportament de urmărire. */
enum class GhostType {
    Blinky,  ///< Urmărește direct Pacman.
    Pinky,   ///< Țintește 4 celule în fața lui Pacman.
    Inky,    ///< Folosește poziția lui Blinky și a lui Pacman.
    Clyde    ///< Urmărește de la distanță și se retrage când este aproape.
};

/** @brief Modul în care se comportă o fantomă. */
enum class GhostMode {
    Chase,       ///< Urmărește Pacman.
    Scatter,     ///< Se duce spre colțul ei.
    Frightened,  ///< Speriată: fuge la întâmplare și poate fi mâncată.
    Eaten        ///< Mâncată: se întoarce în casă pe drumul cel mai scurt.
};

/** @brief Comandă abstractă a jucătorului, independentă de dispozitivul de intrare. */
enum class Command {
    None,       ///< Nu s-a dat nicio comandă.
    MoveUp,     ///< Mută în sus.
    MoveDown,   ///< Mută în jos.
    MoveLeft,   ///< Mută la stânga.
    MoveRight,  ///< Mută la dreapta.
    Pause,      ///< Pauză / reluare.
    Quit        ///< Ieșire din joc.
};

/**
 * @brief Direcția opusă.
 * @param dir Direcția de pornire.
 * @return `Up` <-> `Down`, `Left` <-> `Right`; pentru `None` întoarce `None`.
 */
Direction opposite(Direction dir);

/**
 * @brief Convertește o comandă de mișcare în direcție.
 * @param command Comanda primită de la ascultător.
 * @return Direcția corespunzătoare sau `Direction::None` pentru comenzi care nu sunt de mișcare.
 */
Direction directionFromCommand(Command command);

/** @brief Numele direcției ca text (de exemplu `"Left"`). */
std::string toString(Direction dir);
/** @brief Numele stării jocului ca text (de exemplu `"Running"`). */
std::string toString(GameState state);
/** @brief Numele tipului de fantomă ca text (de exemplu `"Blinky"`). */
std::string toString(GhostType type);
/** @brief Numele modului fantomei ca text (de exemplu `"Frightened"`). */
std::string toString(GhostMode mode);

/**
 * @brief Simbolul unei celule: `#` perete, `.` punct, `o` bilă, `-` casa fantomelor, spațiu gol.
 * @param cell Tipul celulei.
 * @return Caracterul corespunzător.
 */
char toChar(CellType cell);

/**
 * @brief Operația inversă lui toChar().
 * @param symbol Caracterul citit.
 * @param cell   Primește tipul celulei dacă simbolul este valid.
 * @return `true` dacă simbolul este cunoscut; altfel `cell` rămâne neschimbat.
 */
bool cellFromChar(char symbol, CellType& cell);

/** @brief Scrie numele direcției (de exemplu `Left`). */
std::ostream& operator<<(std::ostream& out, Direction dir);
/** @brief Citește numele unei direcții; la nume necunoscut setează `failbit` și lasă `dir` neschimbat. */
std::istream& operator>>(std::istream& in, Direction& dir);
/** @brief Scrie simbolul celulei (vezi toChar()). */
std::ostream& operator<<(std::ostream& out, CellType cell);
/** @brief Scrie numele stării jocului. */
std::ostream& operator<<(std::ostream& out, GameState state);
/** @brief Scrie numele tipului de fantomă. */
std::ostream& operator<<(std::ostream& out, GhostType type);
/** @brief Citește numele unui tip de fantomă; la nume necunoscut setează `failbit`. */
std::istream& operator>>(std::istream& in, GhostType& type);
/** @brief Scrie numele modului fantomei. */
std::ostream& operator<<(std::ostream& out, GhostMode mode);
/** @brief Citește numele unui mod de fantomă; la nume necunoscut setează `failbit`. */
std::istream& operator>>(std::istream& in, GhostMode& mode);

}  // namespace pacman
