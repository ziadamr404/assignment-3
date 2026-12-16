#pragma once

#include "BoardGame_Framework.h"
#include <set>
#include <string>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    std::set<std::string> words;
    int last_x = -1;
    int last_y = -1;

    bool makes_word(char a, char b, char c) const;

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
