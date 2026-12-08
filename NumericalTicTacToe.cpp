#include "NumericalTicTacToe.h"
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard()
    : bgf::Board<char>(3, 3, BLANK), last_number(BLANK) {
    for (int i = 0; i < 10; ++i) {
        used[i] = false;
    }
}

bool NumericalBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char number = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (number < '1' || number > '9') {
        return false;
    }

    int value = number - '0';
    if (used[value]) {
        return false;
    }

    bool odd_turn = (n_moves % 2 == 0);
    if ((value % 2 == 1) != odd_turn) {
        return false;
    }

    board[x][y] = number;
    used[value] = true;
    last_number = number;
    ++n_moves;
    return true;
}

bool NumericalBoard::line_is_15(int r1, int c1, int r2, int c2, int r3, int c3) const {
    if (board[r1][c1] == BLANK || board[r2][c2] == BLANK || board[r3][c3] == BLANK) {
        return false;
    }
    int sum = (board[r1][c1] - '0') + (board[r2][c2] - '0') + (board[r3][c3] - '0');
    return sum == 15;
}

bool NumericalBoard::is_win(const bgf::Player<char>& player) const {
    if (last_number == BLANK) {
        return false;
    }

    bool last_was_odd = ((last_number - '0') % 2 == 1);
    bool player_is_odd = (player.get_symbol() == 'O');
    if (last_was_odd != player_is_odd) {
        return false;
    }

    for (int i = 0; i < 3; ++i) {
        if (line_is_15(i, 0, i, 1, i, 2) || line_is_15(0, i, 1, i, 2, i)) {
            return true;
        }
    }

    return line_is_15(0, 0, 1, 1, 2, 2) || line_is_15(0, 2, 1, 1, 2, 0);
}

bool NumericalBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> NumericalBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int first = (symbol == 'O') ? 1 : 2;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                continue;
            }
            for (int value = first; value <= 9; value += 2) {
                if (!used[value]) {
                    moves.emplace_back(i, j, static_cast<char>('0' + value));
                }
            }
        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<char>(1) {
}

std::shared_ptr<bgf::Player<char>> NumericalConsoleUI::make_player(const std::string& label, char symbol) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> NumericalConsoleUI::setup_players() {
    return {
        make_player("Player 1 (odd numbers)", 'O'),
        make_player("Player 2 (even numbers)", 'E')
    };
}

std::optional<bgf::Move<char>> NumericalConsoleUI::get_human_move(const bgf::Player<char>& player) {
    bool is_odd = (player.get_symbol() == 'O');

    std::cout << "\n" << player.get_name() << ", your numbers are "
        << (is_odd ? "1 3 5 7 9" : "2 4 6 8") << "\n"
        << "Enter row, column and number: ";

    int x, y, number;
    while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Row and column are 0 to 2, number is 1 to 9: ";
    }

    return bgf::Move<char>(x, y, static_cast<char>('0' + number));
}
