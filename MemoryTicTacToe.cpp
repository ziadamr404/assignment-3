#include "MemoryTicTacToe.h"

MemoryTicTacToe::MemoryTicTacToe()
    : bgf::Board<char>(3, 3, ' ') {
}

bool MemoryTicTacToe::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) {
        return false;
    }
    if (board[x][y] != ' ') {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool MemoryTicTacToe::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            return true;
        }
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool MemoryTicTacToe::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<std::vector<char>> MemoryTicTacToe::get_display_matrix() const {
    auto display = board;
    for (auto& row : display)
        for (auto& cell : row)
            if (cell != ' ') cell = '#';
    return display;
}

std::vector<bgf::Move<char>> MemoryTicTacToe::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}
MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const std::string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        }
        else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << ") enter row and column (0-2): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

