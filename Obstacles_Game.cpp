#include "Obstacles_Game.h"
#include <iostream>
#include <limits>
#include <string>

// ==================== ObstaclesBoard ====================

ObstaclesBoard::ObstaclesBoard()
    : bgf::Board<char>(6, 6, BLANK) {
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // Obstacle cells are not BLANK, so they are rejected here too
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    // An even number of moves means both players played (one round).
    // No new obstacles if this move already won the game.
    if (n_moves % 2 == 0 && !has_four(sym)) {
        add_obstacle();
        add_obstacle();
    }
    return true;
}

void ObstaclesBoard::add_obstacle() {
    std::vector<bgf::Move<char>> empty = get_valid_moves(OBSTACLE);
    if (empty.empty()) return;

    std::uniform_int_distribution<int> dist(0, static_cast<int>(empty.size()) - 1);
    bgf::Move<char> cell = empty[dist(rng)];
    board[cell.get_x()][cell.get_y()] = OBSTACLE;
}

bool ObstaclesBoard::has_four(char symbol) const {
    // Directions: right, down, down-right, down-left
    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                int count = 0;
                // Walk from (i, j) while the cells match
                while (count < 4) {
                    int x = i + count * dx[d];
                    int y = j + count * dy[d];
                    if (!in_bounds(x, y) || board[x][y] != symbol) break;
                    ++count;
                }
                if (count == 4) return true;
            }
        }
    }
    return false;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    // Draw = no empty cell left and no winner
    return get_valid_moves(player.get_symbol()).empty() && !is_win(player);
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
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

// ==================== ObstaclesConsoleUI ====================

ObstaclesConsoleUI::ObstaclesConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);

        // Own prompt because this game has no Smart AI
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n> ";
        int choice = 1;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
