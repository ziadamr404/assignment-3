#ifndef FIVEBYFIVE_TICTACTOE_H
#define FIVEBYFIVE_TICTACTOE_H

#include "BoardGame_Framework.h"

class FiveByFiveTicTacToe : public bgf::Board<char> {
public:
    FiveByFiveTicTacToe();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int count_sequences(char symbol) const;
};

#endif