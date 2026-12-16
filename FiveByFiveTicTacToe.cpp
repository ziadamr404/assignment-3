#include "FiveByFiveTicTacToe.h"

FiveByFiveTicTacToe::FiveByFiveTicTacToe()
    : bgf::Board<char>(5, 5, ' ') {
}

bool FiveByFiveTicTacToe::update_board(const bgf::Move<char>& move) {

    if (n_moves >= 24)
        return false;

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (board[x][y] != ' ')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

int FiveByFiveTicTacToe::count_sequences(char symbol) const {

    int count = 0;

    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int x1 = i + dx[d];
                int y1 = j + dy[d];

                int x2 = i + 2 * dx[d];
                int y2 = j + 2 * dy[d];

                if (in_bounds(x1, y1) && in_bounds(x2, y2)) {

                    if (board[i][j] == symbol &&
                        board[x1][y1] == symbol &&
                        board[x2][y2] == symbol) {

                        count++;
                    }
                }
            }
        }
    }

    return count;
}

bool FiveByFiveTicTacToe::is_win(
    const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) >
        count_sequences(opponent);
}

bool FiveByFiveTicTacToe::is_lose(
    const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) <
        count_sequences(opponent);
}

bool FiveByFiveTicTacToe::is_draw(
    const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) ==
        count_sequences(opponent);
}

std::vector<bgf::Move<char>>
FiveByFiveTicTacToe::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    if (n_moves >= 24)
        return moves;

    if (symbol != 'X' && symbol != 'O')
        return moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}