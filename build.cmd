@echo off
rem ======================================================================================
rem  Pacman - construire manuala pe Windows (necesita g++ si SQLite3 in terminalul curent).
rem
rem    build.cmd                   construieste bibliotecile statice si jocul (build\pacman.exe)
rem    build.cmd run               construieste si porneste jocul
rem    build.cmd test              construieste si ruleaza toate unitatile de test
rem    build.cmd test <unitate>    doar o unitate, ex.:  build.cmd test position
rem    build.cmd test <unitate> <argumente>   ex.:  build.cmd test position Position.Ordering
rem                                (argumente: --quiet, --list sau un filtru dupa numele testului)
rem    build.cmd docs              genereaza documentatia Doxygen (build\docs\html\index.html)
rem    build.cmd clean             sterge folderul build
rem
rem  Unitati de test: enums position pacman ghost board score gameconfig highscores
rem                   storage engine game
rem
rem  Variabila de mediu DEBUG=1 (set DEBUG=1) compileaza fara optimizari si cu simboluri -g.
rem
rem  Biblioteca externa SQLite3 (o singura data, in terminalul "MSYS2 UCRT64"):
rem    pacman -S mingw-w64-ucrt-x86_64-sqlite3
rem  Documentatie (optional):  pacman -S mingw-w64-ucrt-x86_64-doxygen
rem ======================================================================================
setlocal

set CXX=g++
set AR=ar
set CXXFLAGS=-std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude
if "%DEBUG%"=="1" set CXXFLAGS=-std=c++17 -Wall -Wextra -Wpedantic -g -O0 -Iinclude
set OBJ=build\obj
set LIB=build\lib
set TESTBIN=build\tests

rem Bibliotecile se leaga intr-un grup (ordinea nu conteaza); SQLite3 la sfarsit.
set LINKLIBS=-L%LIB% -Wl,--start-group -lpacman_enums -lpacman_position -lpacman_pacman -lpacman_ghost -lpacman_board -lpacman_score -lpacman_config -lpacman_highscores -lpacman_sqlite -Wl,--end-group -lsqlite3
set APPOBJS=%OBJ%\GameEngine.o %OBJ%\Renderer.o %OBJ%\Listener.o %OBJ%\Game.o %OBJ%\Demo.o

if /I "%1"=="clean" goto clean
if /I "%1"=="docs" goto docs
if not exist %OBJ% mkdir %OBJ%
if not exist %LIB% mkdir %LIB%

rem ---------- 1. Fisierele obiect ale bibliotecilor ----------
for %%f in (Enums Position Pacman Ghost Board Score GameConfig HighScores ScoreStorage SqliteScoreStorage) do (
    echo [CXX] src\%%f.cpp
    %CXX% %CXXFLAGS% -c src\%%f.cpp -o %OBJ%\%%f.o
    if errorlevel 1 goto error
)

rem ---------- 2. Bibliotecile statice: cate una pentru fiecare clasa de date ----------
echo [AR]  %LIB%\libpacman_enums.a
%AR% rcs %LIB%\libpacman_enums.a %OBJ%\Enums.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_position.a
%AR% rcs %LIB%\libpacman_position.a %OBJ%\Position.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_pacman.a
%AR% rcs %LIB%\libpacman_pacman.a %OBJ%\Pacman.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_ghost.a
%AR% rcs %LIB%\libpacman_ghost.a %OBJ%\Ghost.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_board.a
%AR% rcs %LIB%\libpacman_board.a %OBJ%\Board.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_score.a
%AR% rcs %LIB%\libpacman_score.a %OBJ%\Score.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_config.a
%AR% rcs %LIB%\libpacman_config.a %OBJ%\GameConfig.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_highscores.a
%AR% rcs %LIB%\libpacman_highscores.a %OBJ%\HighScores.o %OBJ%\ScoreStorage.o
if errorlevel 1 goto error

echo [AR]  %LIB%\libpacman_sqlite.a
%AR% rcs %LIB%\libpacman_sqlite.a %OBJ%\SqliteScoreStorage.o
if errorlevel 1 goto error

rem ---------- 3. Aplicatia ----------
for %%f in (GameEngine Renderer Listener Game Demo) do (
    echo [CXX] src\%%f.cpp
    %CXX% %CXXFLAGS% -c src\%%f.cpp -o %OBJ%\%%f.o
    if errorlevel 1 goto error
)

if /I "%1"=="test" goto test

echo [CXX] src\main.cpp
%CXX% %CXXFLAGS% -c src\main.cpp -o %OBJ%\main.o
if errorlevel 1 goto error

echo [LD]  build\pacman.exe
%CXX% %APPOBJS% %OBJ%\main.o %LINKLIBS% -o build\pacman.exe
if errorlevel 1 goto error

echo Build reusit: build\pacman.exe
if /I "%1"=="run" build\pacman.exe
goto end

rem ---------- 4. Unitatile de test ----------
:test
if not exist %OBJ%\tests mkdir %OBJ%\tests
if not exist %TESTBIN% mkdir %TESTBIN%
echo [CXX] tests\test_main.cpp
%CXX% %CXXFLAGS% -Itests -c tests\test_main.cpp -o %OBJ%\tests\test_main.o
if errorlevel 1 goto error

set FAILED=0
set TESTARGS=%3
if not "%2"=="" goto onetest

rem unitatile claselor de date: doar bibliotecile
set EXTRA=
for %%u in (enums position pacman ghost board score gameconfig highscores) do call :rununit %%u
rem unitatile aplicatiei: bibliotecile si obiectele aplicatiei
set EXTRA=%APPOBJS%
for %%u in (storage engine game) do call :rununit %%u
goto testresult

:onetest
set EXTRA=
if /I "%2"=="storage" set EXTRA=%APPOBJS%
if /I "%2"=="engine" set EXTRA=%APPOBJS%
if /I "%2"=="game" set EXTRA=%APPOBJS%
call :rununit %2
goto testresult

:testresult
echo.
if "%FAILED%"=="1" goto testfail
echo Toate unitatile de test au trecut.
goto end

:testfail
echo UNELE UNITATI DE TEST AU ESUAT
exit /b 1

rem Subrutina: compileaza, leaga si ruleaza o unitate de test (%1 = numele unitatii).
:rununit
echo.
echo ===== test_%1
%CXX% %CXXFLAGS% -Itests -c tests\test_%1.cpp -o %OBJ%\tests\test_%1.o
if errorlevel 1 (set FAILED=1& exit /b 1)
%CXX% %OBJ%\tests\test_%1.o %OBJ%\tests\test_main.o %EXTRA% %LINKLIBS% -o %TESTBIN%\test_%1.exe
if errorlevel 1 (set FAILED=1& exit /b 1)
%TESTBIN%\test_%1.exe %TESTARGS%
if errorlevel 1 set FAILED=1
exit /b 0

rem ---------- Documentatia ----------
:docs
where doxygen >nul 2>nul
if errorlevel 1 (
    echo Doxygen nu este instalat. In terminalul "MSYS2 UCRT64" rulati:  pacman -S mingw-w64-ucrt-x86_64-doxygen
    exit /b 1
)
doxygen Doxyfile
if errorlevel 1 goto error
echo Documentatia a fost generata: build\docs\html\index.html
goto end

:clean
if exist build rmdir /s /q build
echo Folderul build a fost sters.
goto end

:error
echo.
echo Compilarea a esuat.
echo Daca eroarea mentioneaza "sqlite3.h" sau "-lsqlite3", instalati biblioteca SQLite3
echo in terminalul "MSYS2 UCRT64":  pacman -S mingw-w64-ucrt-x86_64-sqlite3
exit /b 1

:end
endlocal
