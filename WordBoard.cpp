#include "WordBoard.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, ' ') {

    std::ifstream file("dic.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Could not open dic.txt\n";
        return;
    }

    std::string word;

    while (std::getline(file, word)) {

        for (char& c : word) {
            c = std::toupper(static_cast<unsigned char>(c));
        }

        if (word.length() == 3) {
            words.insert(word);
        }
    }

    file.close();
}

bool WordBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    char symbol = std::toupper(
        static_cast<unsigned char>(move.get_symbol())
    );

    if (x < 0 || x >= 3 || y < 0 || y >= 3)
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol < 'A' || symbol > 'Z')
        return false;

    board[x][y] = symbol;

    last_x = x;
    last_y = y;

    n_moves++;

    return true;
}

bool WordBoard::makes_word(char a, char b, char c) const {

    std::string word;
    word += a;
    word += b;
    word += c;

    std::string reversed = word;

    std::reverse(reversed.begin(), reversed.end());

    return words.count(word) > 0 ||
        words.count(reversed) > 0;
}

bool WordBoard::is_win(
    const bgf::Player<char>& player
) const {

    if (n_moves == 0)
        return false;

    int x = last_x;
    int y = last_y;

    // Row
    if (makes_word(board[x][0], board[x][1], board[x][2]))
        return true;

    // Column
    if (makes_word(board[0][y], board[1][y], board[2][y]))
        return true;

    // Main diagonal
    if (x == y) {
        if (makes_word(board[0][0], board[1][1], board[2][2]))
            return true;
    }

    // Secondary diagonal
    if (x + y == 2) {
        if (makes_word(board[0][2], board[1][1], board[2][0]))
            return true;
    }

    return false;
}

bool WordBoard::is_draw(
    const bgf::Player<char>& player
) const {

    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(
    char symbol
) const {

    std::vector<bgf::Move<char>> moves;

    for (int x = 0; x < 3; x++) {

        for (int y = 0; y < 3; y++) {

            if (board[x][y] == ' ') {

                for (char c = 'A'; c <= 'Z'; c++) {
                    moves.emplace_back(x, y, c);
                }
            }
        }
    }

    return moves;
}