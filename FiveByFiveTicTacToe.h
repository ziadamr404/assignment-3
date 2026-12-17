#ifndef FIVEBYFIVE_TICTACTOE_H
#define FIVEBYFIVE_TICTACTOE_H

#include "BoardGame_Framework.h"
#include <iostream>
#include <limits>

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

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::string name1 = prompt_player_name("Player 1 (X)");
        bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");

        std::string name2 = prompt_player_name("Player 2 (O)");
        bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");

        std::shared_ptr<bgf::Player<char>> p1 = (type1 == bgf::PlayerType::HUMAN)
            ? std::make_shared<bgf::Player<char>>(name1, 'X', type1)
            : std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');

        std::shared_ptr<bgf::Player<char>> p2 = (type2 == bgf::PlayerType::HUMAN)
            ? std::make_shared<bgf::Player<char>>(name2, 'O', type2)
            : std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');

        return { p1, p2 };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }
};

#endif
