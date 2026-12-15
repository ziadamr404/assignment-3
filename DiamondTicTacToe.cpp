#include "DiamondTicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>

// ==================== DiamondBoard====================
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLANK) {
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK  || !is_playable(x, y)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int a = 0; a < 4; ++a) {
        for (int b = 0; b < 4; ++b) {
            if (a == b) continue;

            bool four  = has_line(s, dirs[a][0], dirs[a][1], 4);
            bool three = has_line(s, dirs[b][0], dirs[b][1], 3);

            if (four && three) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25- n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK && is_playable(i, j)) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

bool DiamondBoard::is_playable(int x, int y) const {
    return std::abs(x-3)+std::abs(y-3)<=3;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    auto display = board;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (!is_playable(i, j)) {
                display[i][j] = '.';
            }
        }
    }
    return display;
}
bool DiamondBoard::has_run(int x, int y, int dx, int dy, int len, char s) const {
    for (int k = 0; k < len; ++k) {
        int r = x + k * dx;
        int c = y + k * dy;
        if (!in_bounds(r, c) || board[r][c] != s) {
            return false;
        }
    }
    return true;
}
bool DiamondBoard::has_line(char s, int dx, int dy, int len) const {
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (has_run(x, y, dx, dy, len, s)) {
                return true;
            }
        }
    }
    return false;
}

// ==================== DiamondSmartPlayer ====================
DiamondSmartPlayer::DiamondSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      self_probe(this->name, symbol, bgf::PlayerType::AI),
      opp_probe("Opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) {
    build_lines();
}

char DiamondSmartPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

void DiamondSmartPlayer::build_lines() {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    auto playable = [](int r, int c) { return std::abs(r - 3) + std::abs(c - 3) <= 3; };

    for (int len = 3; len <= 4; ++len) {
        for (const auto& d : dirs) {
            for (int r = 0; r < 7; ++r) {
                for (int c = 0; c < 7; ++c) {
                    Line line;
                    line.len = len;
                    bool ok = true;
                    for (int k = 0; k < len; ++k) {
                        int rr = r + k * d[0];
                        int cc = c + k * d[1];
                        if (rr < 0 || rr > 6 || cc < 0 || cc > 6 || !playable(rr, cc)) {
                            ok = false;
                            break;
                        }
                        line.cells.emplace_back(rr, cc);
                    }
                    if (ok) lines.push_back(std::move(line));
                }
            }
        }
    }
}

int DiamondSmartPlayer::evaluate(const bgf::Board<char>& b) const {
    static const int W3[4] = { 0, 1, 6, 40 };
    static const int W4[5] = { 0, 1, 4, 20, 60 };
    const char opp = opponent_symbol();
    int score = 0;

    for (const Line& line : lines) {
        int mine = 0, theirs = 0;
        for (const auto& [r, c] : line.cells) {
            char ch = b.get_cell(r, c);
            if (ch == symbol) ++mine;
            else if (ch == opp) ++theirs;
        }
        if ((mine && theirs) || (!mine && !theirs)) continue;

        int k = mine ? mine : theirs;
        int w = (line.len == 3) ? W3[k] : W4[k];
        score += mine ? w : -w;
    }
    return score;
}

int DiamondSmartPlayer::pick_depth(int empty_cells) const {
    if (empty_cells <= 8)  return empty_cells;
    if (empty_cells <= 11) return 7;
    if (empty_cells <= 14) return 6;
    if (empty_cells <= 18) return 5;
    return 4;
}

int DiamondSmartPlayer::alphabeta(bgf::Board<char>& b, int depth, int alpha, int beta,
                                  bool maximizing) const {
    const char mover = maximizing ? symbol : opponent_symbol();
    const bgf::Player<char>& probe = maximizing ? self_probe : opp_probe;

    std::vector<bgf::Move<char>> moves = b.get_valid_moves(mover);
    if (moves.empty()) return 0;

    if (depth >= 3) {
        std::vector<std::pair<int, bgf::Move<char>>> scored;
        scored.reserve(moves.size());
        for (const auto& m : moves) {
            b.update_board(m);
            scored.emplace_back(evaluate(b), m);
            b.undo_move(m);
        }
        std::stable_sort(scored.begin(), scored.end(),
            [maximizing](const auto& l, const auto& r) {
                return maximizing ? l.first > r.first : l.first < r.first;
            });
        for (size_t i = 0; i < moves.size(); ++i) moves[i] = scored[i].second;
    }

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

std::optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    const int depth = pick_depth(TOTAL_CELLS - sim->get_n_moves());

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

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
                return std::make_shared<DiamondSmartPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
