#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int find_free_row(int column) const;
    bool has_four(char symbol, int row, int column, int row_step, int column_step) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowSmartPlayer : public bgf::Player<char> {
private:
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;
    static constexpr int TOTAL_CELLS = 42;
    static constexpr int MIN_MOVES_TO_WIN = 7;
    static constexpr int MAX_DEPTH = 7;
    static constexpr int WIN_SCORE = 100000;
    static constexpr int INF = 1000000;

    std::vector<std::array<std::pair<int, int>, 4>> windows;
    bgf::Player<char> self_probe;
    bgf::Player<char> opp_probe;
    std::mt19937 rng{ std::random_device{}() };

    char opponent_symbol() const;
    void build_windows();
    int evaluate(const bgf::Board<char>& b) const;
    int alphabeta(bgf::Board<char>& b, int depth, int alpha, int beta, bool maximizing) const;

public:
    FourInARowSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol);

public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};