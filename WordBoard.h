#pragma once

#include "BoardGame_Framework.h"
#include <set>
#include <string>
#include <vector>
#include <iostream>
#include <limits>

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

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::string name1 = prompt_player_name("Player 1");
        bgf::PlayerType type1 = prompt_player_type("Player 1");

        std::string name2 = prompt_player_name("Player 2");
        bgf::PlayerType type2 = prompt_player_type("Player 2");

        std::shared_ptr<bgf::Player<char>> p1 = (type1 == bgf::PlayerType::HUMAN)
            ? std::make_shared<bgf::Player<char>>(name1, '1', type1)
            : std::make_shared<bgf::RandomPlayer<char>>(name1, '1');

        std::shared_ptr<bgf::Player<char>> p2 = (type2 == bgf::PlayerType::HUMAN)
            ? std::make_shared<bgf::Player<char>>(name2, '2', type2)
            : std::make_shared<bgf::RandomPlayer<char>>(name2, '2');

        return { p1, p2 };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int x, y;
        char letter;
        std::cout << player.get_name() << ", enter row (0-2), column (0-2), and a letter (A-Z): ";
        if (!(std::cin >> x >> y >> letter)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(x, y, letter);
    }
};
