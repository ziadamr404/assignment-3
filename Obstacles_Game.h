#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <vector>

// 6x6 board. After every round, 2 random empty cells become obstacles.
class ObstaclesBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char OBSTACLE = '#';
    std::mt19937 rng{ std::random_device{}() };

    bool has_four(char symbol) const;   // 4 in a row anywhere?
    void add_obstacle();                // block one random empty cell

public:
    ObstaclesBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    // Needed by the Random Computer player
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
public:
    ObstaclesConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
