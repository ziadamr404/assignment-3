#include "FourByFour_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

// ==================== FourByFourBoard ====================

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(x, y)) return false;
    if (board[from_x][from_y] != sym || board[x][y] != BLANK) return false;

    // one step only: horizontal or vertical
    if (std::abs(x - from_x) + std::abs(y - from_y) != 1) return false;

    board[from_x][from_y] = BLANK;
    board[x][y] = sym;
    ++n_moves;
    return true;
}

// used by the AI: put the token back where it was
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    board[*move.get_from_x()][*move.get_from_y()] = move.get_symbol();
    board[move.get_x()][move.get_y()] = BLANK;
    --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // rows and columns
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            if ((board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) ||
                (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s)) {
                return true;
            }
        }
    }

    // diagonals
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if ((board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) ||
                (board[i][j + 2] == s && board[i + 1][j + 1] == s && board[i + 2][j] == s)) {
                return true;
            }
        }
    }
    return false;
}

// the next player has no move to make, so nobody can continue
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return !is_win(player) && get_valid_moves(opponent).empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = { -1, 1, 0, 0 }; // up, down, left, right
    const int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int x = i + dx[d];
                int y = j + dy[d];
                if (in_bounds(x, y) && board[x][y] == BLANK) {
                    moves.emplace_back(x, y, symbol, i, j);
                }
            }
        }
    }
    return moves;
}

// ==================== FourByFourMinimaxPlayer ====================

FourByFourMinimaxPlayer::FourByFourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourByFourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourByFourMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (depth == MAX_DEPTH) return 0;

    char turn = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn);
    if (moves.empty()) return 0;

    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        best_score = is_maximizing ? std::max(best_score, score)
                                   : std::min(best_score, score);
    }
    return best_score;
}

std::optional<bgf::Move<char>> FourByFourMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves; // all moves with the best score

    for (const auto& move : sim_board->get_valid_moves(this->symbol)) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
        }
        if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    if (best_moves.empty()) return std::nullopt;

    // pick one of the equally good moves at random
    std::uniform_int_distribution<std::size_t> pick(0, best_moves.size() - 1);
    return best_moves[pick(rng)];
}

// ==================== FourByFourConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from x y then to x y (0 to 3): ";

    while (!(std::cin >> from_x >> from_y >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
}
