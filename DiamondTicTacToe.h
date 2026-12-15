#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <random>
#include <utility>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool is_playable(int x, int y) const;
    bool has_run(int x, int y, int dx, int dy, int len, char s) const;
    bool has_line(char s, int dx, int dy, int len) const;
public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};
class DiamondSmartPlayer : public bgf::Player<char> {
private:

    struct Line {
        std::vector<std::pair<int, int>> cells;
        int len;
    };

    static constexpr int TOTAL_CELLS = 25;
    static constexpr int MIN_MOVES_TO_WIN = 11;
    static constexpr int WIN_SCORE = 100000;
    static constexpr int INF = 1000000;

    std::vector<Line> lines;
    bgf::Player<char> self_probe;
    bgf::Player<char> opp_probe;
    std::mt19937 rng{ std::random_device{}() };

    char opponent_symbol() const;
    void build_lines();
    int evaluate(const bgf::Board<char>& b) const;
    int pick_depth(int empty_cells) const;
    int alphabeta(bgf::Board<char>& b, int depth, int alpha, int beta, bool maximizing) const;

public:
    DiamondSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};


class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};