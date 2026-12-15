#include "SUS_Game.h"
#include <iostream>
#include <limits>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK), score_s(0), score_u(0) {
}

bool SUSBoard::is_sus(int r1, int c1, int r2, int c2, int r3, int c3) const {
    return board[r1][c1] == 'S' && board[r2][c2] == 'U' && board[r3][c3] == 'S';
}

int SUSBoard::count_sus() const {
    int total = 0;

    for (int i = 0; i < 3; ++i) {
        if (is_sus(i, 0, i, 1, i, 2)) {
            ++total;
        }
        if (is_sus(0, i, 1, i, 2, i)) {
            ++total;
        }
    }

    if (is_sus(0, 0, 1, 1, 2, 2)) {
        ++total;
    }
    if (is_sus(0, 2, 1, 1, 2, 0)) {
        ++total;
    }

    return total;
}

bool SUSBoard::is_full() const {
    return n_moves == 9;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (letter != 'S' && letter != 'U') {
        return false;
    }

    int before = count_sus();
    board[x][y] = letter;
    int gained = count_sus() - before;

    if (letter == 'S') {
        score_s += gained;
    }
    else {
        score_u += gained;
    }

    ++n_moves;
    return true;
}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (!is_full()) {
        return false;
    }
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (!is_full()) {
        return false;
    }
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (!is_full()) {
        return false;
    }
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) == get_score(other);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSConsoleUI::SUSConsoleUI(std::shared_ptr<SUSBoard> board)
    : bgf::ConsoleUI<char>(1), board(board) {
}

void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    std::cout << "Score - S: " << board->get_score('S')
        << "   U: " << board->get_score('U') << "\n";
}

std::shared_ptr<bgf::Player<char>> SUSConsoleUI::make_player(const std::string& label, char symbol) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    return {
        make_player("Player 1 (plays S)", 'S'),
        make_player("Player 2 (plays U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    int x, y;
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
