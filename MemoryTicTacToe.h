#ifndef MEMORY_TICTACTOE_H
#define MEMORY_TICTACTOE_H

#include <array>
#include <memory>
#include <optional>
#include <vector>
#include "BoardGame_Framework.h"

class MemoryTicTacToe : public bgf::Board<char> {
public:
    MemoryTicTacToe();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
