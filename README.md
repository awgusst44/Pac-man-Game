# Pacman (C++)

**Autor:** Iulia Moisei  |  **Disciplina:** Metaprogramare (C++)  |  **An:** 2026  |  **Versiune:** 1.0

## 1. Descrierea proiectului
**Pacman** este o implementare în C++17 a jocului clasic, care rulează în consolă. Jucătorul conduce personajul Pacman printr-un labirint, mănâncă toate punctele și evită fantomele. Proiectul a fost construit pe parcursul laboratoarelor și ilustrează: clase de date cu constructori și operatori, o clasă abstractă pentru desenare, containere și algoritmi STL, fluxuri de intrare/ieșire, smart pointers, biblioteci statice, o bibliotecă externă (SQLite3), teste unitare și documentație Doxygen.

**Arhitectura:**
```
Listener --(Command)--> GameEngine --(starea, doar citire)--> Renderer
                            |
                          Game  (deține componentele și înregistrează scorurile prin ScoreStorage)
```
- **`GameEngine`** — logica jocului (mișcare, fantome, coliziuni, scor); nu știe nimic despre ecran sau tastatură.
- **`Renderer`** (clasă abstractă) / `ConsoleRenderer` — desenează starea motorului în consolă, cu culori ANSI.
- **`Listener`** (interfață) / `ConsoleListener` — citește tastatura și o traduce în comenzi abstracte.
- **`Game`** — leagă componentele; la sfârșitul jocului salvează scorul într-un `ScoreStorage` (bază de date SQLite sau fișier text).
- **Clasele de date** (`Position`, `Pacman`, `Ghost`, `Board`, `Score`, `GameConfig`, `HighScores`) — fiecare în propria bibliotecă statică (secțiunea 8).

Nivelul este un fișier text, `levels/level1.txt` (`#` perete, `.` punct, `o` bilă de putere, `P` Pacman, `G` fantomă, spațiu = gol; rândurile care încep cu `;` sunt comentarii). Dacă fișierul lipsește, se folosește un nivel încorporat. Un nivel în care nu toate punctele pot fi mâncate este respins la încărcare.

## 2. Regulile jocului
1. Pacman se mișcă continuu în direcția curentă; jucătorul poate cere o schimbare de direcție, care se aplică imediat ce celula din noua direcție este liberă.
2. Pacman nu poate trece prin pereți și nu poate intra în casa fantomelor. Pe rândurile cu marginile deschise, ieșirea pe o parte aduce personajul pe partea opusă (tunel).
3. Un punct mâncat aduce **10 puncte**, o bilă de putere **50**.
4. După o bilă de putere, fantomele devin **speriate** pentru un timp limitat. Fantomele speriate pot fi mâncate (**200 de puncte**) și se întorc în casă pe drumul cel mai scurt.
5. Dacă Pacman atinge o fantomă care nu este speriată, pierde o viață, iar personajele revin la start. Jucătorul începe cu **3 vieți**.
6. **Victorie:** toate punctele și bilele au fost mâncate. **Înfrângere:** viețile au ajuns la 0.
7. După victorie sau înfrângere, o tastă de mișcare pornește un joc nou (recordul se păstrează).
8. Scorul se înregistrează la victorie, la înfrângere și la ieșirea cu `Q`, într-o tabelă cu cele mai bune 5 scoruri.

**Fantome:** alternează între `Scatter` (se duc spre colțul lor) și `Chase` (urmăresc). *Blinky* țintește direct Pacman, *Pinky* 4 celule în fața lui, *Inky* folosește poziția lui Blinky și a lui Pacman, *Clyde* urmărește de la distanță și se retrage când este aproape. Fantomele nu se întorc pe loc și nu reintră în casă decât după ce au fost mâncate.

**Comenzi:** `W` `A` `S` `D` sau săgețile — mișcare, `P` — pauză, `Q` — ieșire.

## 3. Dependențe

| Ce | Versiune / detalii | La ce se folosește |
|---|---|---|
| **Sistem de operare** | Windows 10/11 (testat); Linux funcționează și el | rularea jocului |
| **Mediu de dezvoltare** | Visual Studio Code, cu extensia *C/C++* (Microsoft) | editare, terminal |
| **Compilator** | `g++` cu suport C++17 (MinGW-w64 din **MSYS2 UCRT64**, g++ 16.2.0 testat; orice g++ ≥ 9 este suficient) | compilarea codului |
| **Instrumente de construire** | `ar` (din binutils, vine cu compilatorul); opțional `make` | bibliotecile statice, construire |
| **Bibliotecă terță: SQLite3** | `mingw-w64-ucrt-x86_64-sqlite3` (Linux: `libsqlite3-dev`) | păstrarea scorurilor |
| **Doxygen** *(opțional)* | `mingw-w64-ucrt-x86_64-doxygen` (Linux: `doxygen`) | generarea documentației |
| **Git** | orice versiune recentă | controlul versiunilor |

Testele **nu** au nevoie de o bibliotecă externă: folosesc un mini-framework propriu, `tests/TestFramework.hpp` (header-only, cu macrourile `TEST`, `CHECK`, `CHECK_EQ`, `REQUIRE`...).

**Instalarea dependențelor (o singură dată)**, în terminalul **MSYS2 UCRT64**:
```
pacman -S mingw-w64-ucrt-x86_64-toolchain
pacman -S mingw-w64-ucrt-x86_64-sqlite3
pacman -S mingw-w64-ucrt-x86_64-doxygen        (opțional)
```
Apoi `C:\msys64\ucrt64\bin` trebuie să fie în variabila `Path` (verificare: `g++ --version`).

## 4. Construirea aplicației

### Windows (cmd / PowerShell) — `build.cmd`
```
build.cmd                  construiește bibliotecile statice și jocul (build\pacman.exe)
build.cmd run              construiește și pornește jocul
build.cmd test             construiește și rulează toate unitățile de test
build.cmd test position    doar o unitate de test
build.cmd docs             generează documentația Doxygen
build.cmd clean            șterge folderul build
```
Scriptul face, în ordine: (1) compilează sursele bibliotecilor în `build\obj`, (2) creează bibliotecile statice în `build\lib` cu `ar rcs`, (3) compilează aplicația, (4) o leagă cu bibliotecile și cu SQLite3. `set DEBUG=1` compilează fără optimizări și cu simboluri de depanare.

### Linux sau terminal MSYS2 — `Makefile`
```
make                       construiește bibliotecile și jocul (build/pacman)
make libs                  doar bibliotecile statice (build/lib/*.a)
make run                   construiește și pornește jocul
make test                  construiește și rulează toate unitățile de test
make docs                  generează documentația Doxygen
make clean                 șterge folderul build
make help                  lista tuturor țintelor și variabilelor
```
Makefile-ul este flexibil, controlat prin variabile în linia de comandă:

| Variabilă | Efect | Exemplu |
|---|---|---|
| `DEBUG=1` | fără optimizări, cu `-g` | `make DEBUG=1` |
| `SANITIZE=1` | AddressSanitizer + UndefinedBehaviorSanitizer | `make test SANITIZE=1` |
| `TEST_UNITS` | doar unitățile de test alese | `make test TEST_UNITS="position board"` |
| `TEST_ARGS` | argumente pentru testele rulate | `make test TEST_ARGS=--quiet` |
| `CXX`, `AR`, `DOXYGEN` | alt compilator / arhivator / Doxygen | `make CXX=clang++` |
| `SQLITE_CFLAGS`, `SQLITE_LIBS` | locul SQLite3, dacă nu este cel obișnuit | `make SQLITE_LIBS="-L/cale -lsqlite3"` |

Lista bibliotecilor și a surselor lor este la începutul `Makefile`-ului (`LIBS`, `SRC_<nume>`); o regulă generică construiește fiecare bibliotecă, iar o altă regulă construiește fiecare unitate de test. Fișierele de dependențe (`-MMD`) fac ca modificarea unui header să recompileze doar ce depinde de el.

### Compilare manuală, pas cu pas
```
mkdir build\obj
mkdir build\lib

:: 1. fișierul obiect al unei clase
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/Position.cpp -o build/obj/Position.o

:: 2. biblioteca statică din fișierul obiect
ar rcs build/lib/libpacman_position.a build/obj/Position.o

:: (la fel pentru celelalte clase; vezi build.cmd)

:: 3. aplicația
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/main.cpp -o build/obj/main.o

:: 4. legarea: bibliotecile proprii, apoi biblioteca externă (-lsqlite3)
g++ build/obj/GameEngine.o build/obj/Renderer.o build/obj/Listener.o build/obj/Game.o build/obj/Demo.o build/obj/main.o ^
    -Lbuild/lib -Wl,--start-group -lpacman_enums -lpacman_position -lpacman_pacman -lpacman_ghost ^
    -lpacman_board -lpacman_score -lpacman_config -lpacman_highscores -lpacman_sqlite -Wl,--end-group ^
    -lsqlite3 -o build/pacman
```
`ar rcs` creează arhiva (`c`), adaugă sau înlocuiește fișierele obiect (`r`) și scrie indexul simbolurilor (`s`). `-L<folder>` spune unde se caută bibliotecile, `-l<nume>` leagă `lib<nume>.a`, iar `-Wl,--start-group … --end-group` permite bibliotecilor să se refere una pe alta, fără să conteze ordinea.

## 5. Rularea
```
build\pacman.exe                         pornește jocul (nivel: levels/level1.txt, scoruri: highscores.db)
build\pacman.exe --level <fișier>        încarcă alt nivel
build\pacman.exe --name <nume>           numele jucătorului în tabela de scoruri
build\pacman.exe --scores                afișează tabela de scoruri și iese
build\pacman.exe --scores-file <fișier>  unde se păstrează scorurile: *.db = SQLite, altfel fișier text
build\pacman.exe --demo                  demonstrația codului (constructori, STL, fluxuri, smart pointers, SQLite)
build\pacman.exe --help                  lista opțiunilor
```
Rulați jocul într-un terminal modern (Windows Terminal sau terminalul din VS Code): culorile folosesc coduri ANSI.

## 6. Testele
Directorul `tests/` conține testele unitare. **Fiecare fișier `tests/test_<nume>.cpp` este o unitate de test**, compilată într-un executabil separat (`build/tests/test_<nume>`), legat cu `tests/test_main.cpp` și cu bibliotecile necesare.

| Unitate | Clasa testată | Biblioteca | Teste |
|---|---|---|---:|
| `enums` | enum-urile și funcțiile lor | `libpacman_enums.a` | 11 |
| `position` | `Position` | `libpacman_position.a` | 19 |
| `pacman` | `Pacman` | `libpacman_pacman.a` | 14 |
| `ghost` | `Ghost` | `libpacman_ghost.a` | 16 |
| `board` | `Board` | `libpacman_board.a` | 26 |
| `score` | `Score` | `libpacman_score.a` | 11 |
| `gameconfig` | `GameConfig` | `libpacman_config.a` | 9 |
| `highscores` | `ScoreEntry`, `HighScores` | `libpacman_highscores.a` | 21 |
| `storage` | `TextScoreStorage`, `SqliteScoreStorage` | `libpacman_highscores.a`, `libpacman_sqlite.a` | 14 |
| `engine` | `GameEngine` | aplicația | 9 |
| `game` | `Game`, `Renderer` (clasă abstractă) | aplicația | 2 |
| | | **Total** | **152** |

Unitățile pentru clasele de date (primele opt) se leagă **doar** cu bibliotecile lor, deci demonstrează și că bibliotecile sunt independente.

**Ce se testează la fiecare clasă de date:** constructorul implicit, cel cu parametri (inclusiv valori invalide), constructorul de copiere (independența copiilor, copie profundă la `Board`), atribuirea (inclusiv auto-atribuirea), operatorii de comparare, metodele clasei, operatorii `<<` / `>>` (formatul, citire înapoi, formate greșite care lasă obiectul neschimbat).

```
make test                                   (Linux / MSYS2)       build.cmd test              (Windows)
make test TEST_UNITS="position board"                             build.cmd test position
make test TEST_ARGS=Position.Ordering                             build.cmd test position Position.Ordering
make test TEST_ARGS=--quiet                                       (doar eșecurile și rezumatul)
make test SANITIZE=1                                              (cu AddressSanitizer)
build/tests/test_position --list            (lista testelor unei unități)
```
La final se afișează `Toate unitatile de test au trecut.`; dacă măcar un test eșuează, se afișează fișierul, linia și valorile comparate, iar comanda se termină cu cod de eroare diferit de 0.

**Scrierea unui test nou:**
```cpp
#include "TestFramework.hpp"
#include "Position.hpp"

TEST(Position, MovedUp) {                      // TEST(Grup, Nume)
    pacman::Position p(5, 5);
    CHECK_EQ(p.moved(pacman::Direction::Up).y, 4);
}
```
Pentru o clasă nouă se adaugă `tests/test_<nume>.cpp` și numele ei în `DATA_UNITS` / `APP_UNITS` din `Makefile` (și în lista din `build.cmd`).

## 7. Documentația codului
Codul este documentat cu **Doxygen** (comentarii în stil JavaDoc: `/** ... */`, `@brief`, `@param`, `@return`). **Fiecare fișier antet** conține:
- **metainformația:** numele proiectului, autorul (`@author`), versiunea (`@version`), anul (`@date`);
- **descrierea clasei** (sau a altui tip de date) și, la clasele de date, formatul textului scris de `operator<<`;
- **descrierea fiecărei metode**, cu parametrii (`@param`), valoarea întoarsă (`@return`), precondiții (`@pre`) și observații (`@note`); câmpurile și valorile enum-urilor au descrieri scurte (`///<`).

Generarea documentației HTML:
```
make docs            (Linux / MSYS2)          build.cmd docs         (Windows)
```
Rezultatul este în `build/docs/html/index.html` (pagina principală este acest README). Configurația este în fișierul `Doxyfile`; elementele nedocumentate sunt semnalate ca avertismente.

## 8. Structura proiectului

**Bibliotecile statice** (câte una pentru fiecare clasă de date):

| Bibliotecă | Conține | Sursă | Depinde de |
|---|---|---|---|
| `libpacman_enums.a` | enum-urile și funcțiile lor | `Enums.cpp` | — |
| `libpacman_position.a` | `Position` | `Position.cpp` | enums |
| `libpacman_pacman.a` | `Pacman` | `Pacman.cpp` | position, enums |
| `libpacman_ghost.a` | `Ghost` | `Ghost.cpp` | position, enums |
| `libpacman_board.a` | `Board` | `Board.cpp` | position, enums |
| `libpacman_score.a` | `Score` | `Score.cpp` | — |
| `libpacman_config.a` | `GameConfig` | `GameConfig.cpp` | — |
| `libpacman_highscores.a` | `ScoreEntry`, `HighScores`, `ScoreStorage`, `TextScoreStorage` | `HighScores.cpp`, `ScoreStorage.cpp` | — |
| `libpacman_sqlite.a` | `SqliteScoreStorage` | `SqliteScoreStorage.cpp` | **SQLite3** (externă) |

Aplicația (`GameEngine`, `Renderer`, `Listener`, `Game`, `Demo`, `main`) este compilată direct în executabil. Simbolurile SQLite apar doar în `libpacman_sqlite.a`.

**Fișierele proiectului:**
```
include/    Enums.hpp  Position.hpp  Pacman.hpp  Ghost.hpp  Board.hpp  Score.hpp  GameConfig.hpp
            Types.hpp (antet de comoditate)  StreamParsing.hpp (ajutoare interne)
            HighScores.hpp  ScoreStorage.hpp  SqliteScoreStorage.hpp
            GameEngine.hpp  Renderer.hpp  Listener.hpp  Game.hpp  Demo.hpp
src/        câte un .cpp pentru fiecare antet, plus main.cpp
tests/      TestFramework.hpp  TestSupport.hpp  test_main.cpp  test_<unitate>.cpp (11 unități)
levels/     level1.txt
build.cmd   construire, teste și documentație pe Windows
Makefile    construire, teste și documentație pe Linux / MSYS2
Doxyfile    configurația Doxygen
.gitignore  ignoră build/, *.o, *.a, *.exe, *.db
prompts_lab01.md ...  prompturile LLM folosite
README.md
```

## 9. Note de proiectare
- **Clase de date:** fiecare are constructor implicit, cu parametri, de copiere, operator de atribuire (sigur la auto-atribuire), operatori de comparare (`== !=`; `< > <= >=` doar la `Position` și `Score`, unde ordinea are sens) și operatori `<<` / `>>`. La format greșit, `>>` setează `failbit` și lasă obiectul neschimbat. `Board` are copie profundă.
- **Clasa abstractă `Renderer`:** funcții virtuale pure, destructor virtual, fără copiere; metoda `render()` fixează ordinea desenării, iar clasele derivate decid doar cum se desenează fiecare element.
- **STL:** `std::array`, `std::map`, `std::set`, `std::queue`, `std::optional`; algoritmi pentru căutare (`find_if`, `min_element`), sortare (`sort`), comparare (`equal`, `includes`) și copiere (`copy`, `copy_if`).
- **Memorie:** fără `new`/`delete`; `std::unique_ptr` pentru `Renderer`, `Listener` și `ScoreStorage`, `std::shared_ptr<const GameConfig>` pentru configurația partajată, ștergătoare proprii pentru resursele SQLite.
- **Stocare:** jocul depinde doar de interfața `ScoreStorage`; `SqliteScoreStorage` ascunde SQLite în implementare (idiomul *pimpl*), deci doar `SqliteScoreStorage.cpp` include `<sqlite3.h>`.
