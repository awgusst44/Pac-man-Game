/**
 * @file    TestSupport.hpp
 * @brief   Ajutoare comune pentru teste: desenator și ascultător false, `roundTrip`.
 *
 * @par Proiect
 * Pacman - joc în C++17, realizat ca proiect de laborator la disciplina Metaprogramare (C++).
 *
 * @author    AUTOR_NUME
 * @version   1.0
 * @date      2026
 */
#pragma once

#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "Listener.hpp"
#include "Renderer.hpp"

namespace testsupport {

/**
 * @brief Scrie un obiect într-un flux, îl citește înapoi și compară rezultatul cu originalul.
 * @tparam T Tipul testat (are `operator<<`, `operator>>`, `operator==` și constructor implicit).
 * @return `true` dacă citirea a reușit și obiectul citit este egal cu cel scris.
 */
template <typename T>
bool roundTrip(const T& original) {
    std::stringstream stream;
    stream << original;
    T restored;
    stream >> restored;
    return static_cast<bool>(stream) && restored == original;
}

/// Jurnalul apelurilor unui desenator de test (partajat, ca să poată fi citit după ce desenatorul
/// a fost mutat într-un Game).
using CallLog = std::shared_ptr<std::vector<std::string>>;

/// Creează un jurnal gol.
inline CallLog makeLog() { return std::make_shared<std::vector<std::string>>(); }

/**
 * @brief Desenator fals: nu desenează, doar înregistrează ordinea apelurilor.
 */
class RecordingRenderer : public pacman::Renderer {
public:
    /// @param log Jurnalul în care se scriu apelurile (implicit unul nou).
    explicit RecordingRenderer(CallLog log = makeLog()) : log_(std::move(log)) {}

    void init() override { log_->push_back("init"); }
    void shutdown() override { log_->push_back("shutdown"); }

protected:
    void beginFrame() override { log_->push_back("begin"); }
    void drawBoard(const pacman::Board&) override { log_->push_back("board"); }
    void drawPacman(const pacman::Pacman&) override { log_->push_back("pacman"); }
    void drawGhost(const pacman::Ghost&) override { log_->push_back("ghost"); }
    void drawHud(const pacman::Score&, int, int) override { log_->push_back("hud"); }
    void drawStatus(pacman::GameState, const pacman::Score&) override { log_->push_back("status"); }
    void endFrame() override { log_->push_back("end"); }

private:
    CallLog log_;
};

/**
 * @brief Ascultător fals: întoarce, pe rând, comenzile dintr-un scenariu, apoi `Command::None`.
 */
class ScriptedListener : public pacman::Listener {
public:
    /// @param script Comenzile, în ordinea în care vor fi întoarse.
    explicit ScriptedListener(std::vector<pacman::Command> script) : script_(std::move(script)) {}

    pacman::Command poll() override {
        return index_ < script_.size() ? script_[index_++] : pacman::Command::None;
    }

private:
    std::vector<pacman::Command> script_;
    std::size_t index_{0};
};

}  // namespace testsupport
