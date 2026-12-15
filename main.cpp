#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "MemoryTicTacToe.h"
#include "NumericalTicTacToe.h"
#include "MisereTicTacToe.h"
#include "DiamondTicTacToe.h"
#include "FourInARow_Game.h"
#include "SUS_Game.h"
#include <iostream>
#include <limits>

void play_memory_xo() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryTicTacToe>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_MisereTicTacToe() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_DiamondTicTacToe() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1.Memory Tic-Tac-Toe (3x3) \n"
            << "2.Numerical Tic-Tac-Toe (3x3)\n"
            << "3. \n"
            << "4.SUS Game\n"
            << "5.Four-in-a-row\n"
            << "6.\n"
            << "7.\n"
            << "8.MisereTicTacToe (3x3)\n"
            << "9.DiamondTicTacToe(5x5)\n"
            << "10\n"
            << "11.\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_memory_xo();
            break;
        case 2:
            play_numerical();
            break;
        case 3:

            break;
        case 4:
            play_sus();
            break;
        case 5:
            play_four_in_a_row();
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            play_MisereTicTacToe();
            break;
        case 9:
            play_DiamondTicTacToe();
            break;
        case 10:
            break;
        case 11:
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}