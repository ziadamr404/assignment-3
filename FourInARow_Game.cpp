#include "FourInARow_Game.h"
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInARowBoard::find_free_row(int column) const {
    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][column] == BLANK) {
            return row;
        }
    }
    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int column = move.get_y();
    char symbol = move.get_symbol();

    if (column < 0 || column >= columns) {
        return false;
    }

    int row = find_free_row(column);
    if (row == -1) {
        return false;
    }

    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool FourInARowBoard::has_four(char symbol, int row, int column, int row_step, int column_step) const {
    for (int i = 0; i < 4; ++i) {
        int r = row + i * row_step;
        int c = column + i * column_step;

        if (!in_bounds(r, c) || board[r][c] != symbol) {
            return false;
        }
    }
    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (has_four(symbol, row, column, 0, 1) ||
                has_four(symbol, row, column, 1, 0) ||
                has_four(symbol, row, column, 1, 1) ||
                has_four(symbol, row, column, 1, -1)) {
                return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int column = 0; column < columns; ++column) {
        int row = find_free_row(column);
        if (row != -1) {
            moves.emplace_back(row, column, symbol);
        }
    }
    return moves;
}

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(1) {
}

std::shared_ptr<bgf::Player<char>> FourInARowConsoleUI::make_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);

    std::cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> ";

    int choice;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2) {
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    return {
        make_player("Player 1 (X)", 'X'),
        make_player("Player 2 (O)", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), choose a column (0 to 6): ";

    int column;
    while (!(std::cin >> column) || column < 0 || column > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a number between 0 and 6: ";
    }

    return bgf::Move<char>(0, column, player.get_symbol());
}
