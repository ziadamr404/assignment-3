#include "FourInARow_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>5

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

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int column = move.get_y();
    if (column < 0 || column >= columns) {
        return false;
    }

    for (int row = 0; row < rows; ++row) {
        if (board[row][column] != BLANK) {
            board[row][column] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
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

FourInARowSmartPlayer::FourInARowSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      self_probe(this->name, symbol, bgf::PlayerType::AI),
      opp_probe("Opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) {
    build_windows();
}

char FourInARowSmartPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

void FourInARowSmartPlayer::build_windows() {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (const auto& d : dirs) {
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                int end_r = r + 3 * d[0];
                int end_c = c + 3 * d[1];
                if (end_r < 0 || end_r >= ROWS || end_c < 0 || end_c >= COLS) continue;

                std::array<std::pair<int, int>, 4> w;
                for (int k = 0; k < 4; ++k) {
                    w[k] = { r + k * d[0], c + k * d[1] };
                }
                windows.push_back(w);
            }
        }
    }
}

int FourInARowSmartPlayer::evaluate(const bgf::Board<char>& b) const {
    static const int W[5] = { 0, 1, 10, 50, 0 };
    const char opp = opponent_symbol();
    int score = 0;

    for (int r = 0; r < ROWS; ++r) {
        char ch = b.get_cell(r, COLS / 2);
        if (ch == symbol) score += 3;
        else if (ch == opp) score -= 3;
    }

    for (const auto& w : windows) {
        int mine = 0, theirs = 0;
        for (const auto& [r, c] : w) {
            char ch = b.get_cell(r, c);
            if (ch == symbol) ++mine;
            else if (ch == opp) ++theirs;
        }
        if (mine && theirs) continue;
        if (mine) score += W[mine];
        else if (theirs) score -= W[theirs] + (theirs == 3 ? 30 : 0);
    }
    return score;
}

int FourInARowSmartPlayer::alphabeta(bgf::Board<char>& b, int depth, int alpha, int beta,
                                     bool maximizing) const {
    const char mover = maximizing ? symbol : opponent_symbol();
    const bgf::Player<char>& probe = maximizing ? self_probe : opp_probe;

    std::vector<bgf::Move<char>> moves = b.get_valid_moves(mover);
    if (moves.empty()) return 0;

    std::stable_sort(moves.begin(), moves.end(),
        [](const bgf::Move<char>& l, const bgf::Move<char>& r) {
            return std::abs(l.get_y() - COLS / 2) < std::abs(r.get_y() - COLS / 2);
        });

    int best = maximizing ? -INF : INF;

    for (const auto& m : moves) {
        b.update_board(m);

        int score;
        if (b.get_n_moves() >= MIN_MOVES_TO_WIN && b.is_win(probe)) {
            score = maximizing ? (WIN_SCORE + depth) : -(WIN_SCORE + depth);
        }
        else if (b.get_n_moves() == TOTAL_CELLS) {
            score = 0;
        }
        else if (depth == 1) {
            score = evaluate(b);
        }
        else {
            score = alphabeta(b, depth - 1, alpha, beta, !maximizing);
        }

        b.undo_move(m);

        if (maximizing) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        }
        else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (alpha >= beta) break;
    }
    return best;
}

std::optional<bgf::Move<char>> FourInARowSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;
    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;
    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;
    const int depth = std::min(MAX_DEPTH, TOTAL_CELLS - sim->get_n_moves());
    int best_score = -INF - 1;
    std::vector<bgf::Move<char>> best_moves;
    for (const auto& m : candidates) {
        sim->update_board(m);
        int score;
        if (sim->get_n_moves() >= MIN_MOVES_TO_WIN && sim->is_win(self_probe)) {
            sim->undo_move(m);
            return m;
        }
        else if (sim->get_n_moves() == TOTAL_CELLS) score = 0;
        else if (depth <= 1) score = evaluate(*sim);
        else score = alphabeta(*sim, depth - 1, -INF, INF, false);
        sim->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(m);
        }
        else if (score == best_score) {
            best_moves.push_back(m);
        }
    }
    std::uniform_int_distribution<size_t> dist(0, best_moves.size() - 1);
    return best_moves[dist(rng)];
}



FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(1) {
}

std::shared_ptr<bgf::Player<char>> FourInARowConsoleUI::make_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourInARowSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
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
