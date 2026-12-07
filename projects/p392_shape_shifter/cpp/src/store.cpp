#include "app.hpp"

Piece::Piece()
    : id(0), kind('S'), size(1), rot(0), placed(false), x(0), y(0) {}

Piece::Piece(int id_value, char kind_value, int size_value, int rot_value,
             bool placed_value, int x_value, int y_value)
    : id(id_value), kind(kind_value), size(size_value), rot(rot_value),
      placed(placed_value), x(x_value), y(y_value) {}

Piece Piece::clone() const {
    return Piece(id, kind, size, rot, placed, x, y);
}

Snapshot::Snapshot(const std::string &action_value,
                   const std::map<int, Piece> &pieces_value)
    : action(action_value), pieces(pieces_value) {}

Game::Game()
    : initialized(false), width(0), height(0), target(), pieces(),
      undo_stack() {}

void Game::reset(int width_value, int height_value,
                 const std::string &mask) {
    initialized = true;
    width = width_value;
    height = height_value;
    target.assign(static_cast<std::size_t>(height),
                  std::vector<bool>(static_cast<std::size_t>(width), false));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            target[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] =
                mask[static_cast<std::size_t>(y * width + x)] == '1';
        }
    }
    pieces.clear();
    undo_stack.clear();
}

std::vector<std::pair<int, int> > shape_cells(char kind, int size, int rot) {
    std::vector<std::pair<int, int> > cells;
    int turn = rot % 4;
    if (kind == 'S') {
        for (int dy = 0; dy < size; ++dy) {
            for (int dx = 0; dx < size; ++dx) {
                cells.push_back(std::make_pair(dx, dy));
            }
        }
    } else if (kind == 'T') {
        for (int dy = 0; dy < size; ++dy) {
            for (int dx = 0; dx <= dy; ++dx) {
                std::pair<int, int> point;
                if (turn == 0) {
                    point = std::make_pair(dx, dy);
                } else if (turn == 1) {
                    point = std::make_pair(dy, size - 1 - dx);
                } else if (turn == 2) {
                    point = std::make_pair(size - 1 - dx, size - 1 - dy);
                } else {
                    point = std::make_pair(size - 1 - dy, dx);
                }
                cells.push_back(point);
            }
        }
    } else {
        int center = (size - 1) / 2;
        int radius = center;
        for (int dy = 0; dy < size; ++dy) {
            for (int dx = 0; dx < size; ++dx) {
                if (std::abs(dx - center) + std::abs(dy - center) <= radius) {
                    cells.push_back(std::make_pair(dx, dy));
                }
            }
        }
    }
    return cells;
}

std::vector<std::pair<int, int> > piece_cells(const Piece &piece) {
    std::vector<std::pair<int, int> > cells;
    std::vector<std::pair<int, int> > local =
        shape_cells(piece.kind, piece.size, piece.rot);
    for (std::size_t index = 0; index < local.size(); ++index) {
        cells.push_back(std::make_pair(piece.x + local[index].first,
                                       piece.y + local[index].second));
    }
    return cells;
}

bool in_board(const Game &game, int x, int y) {
    return x >= 0 && y >= 0 && x < game.width && y < game.height;
}

std::map<int, int> occupied_map(const Game &game, int ignore_id) {
    std::map<int, int> marks;
    for (std::map<int, Piece>::const_iterator it = game.pieces.begin();
         it != game.pieces.end(); ++it) {
        const Piece &piece = it->second;
        if (!piece.placed || piece.id == ignore_id) {
            continue;
        }
        std::vector<std::pair<int, int> > cells = piece_cells(piece);
        for (std::size_t index = 0; index < cells.size(); ++index) {
            int key = cells[index].second * game.width + cells[index].first;
            marks[key] = piece.id;
        }
    }
    return marks;
}

std::vector<Piece> sorted_pieces(const Game &game) {
    std::vector<Piece> result;
    for (std::map<int, Piece>::const_iterator it = game.pieces.begin();
         it != game.pieces.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

std::string validate_placement(const Game &game, const Piece &piece,
                               int x, int y, int rot) {
    if (x < 0 || y < 0 || x + piece.size > game.width ||
        y + piece.size > game.height) {
        return "ERR BOUNDS";
    }
    std::map<int, int> marks = occupied_map(game, piece.id);
    std::vector<std::pair<int, int> > cells =
        shape_cells(piece.kind, piece.size, rot);
    for (std::size_t index = 0; index < cells.size(); ++index) {
        int cx = x + cells[index].first;
        int cy = y + cells[index].second;
        if (!in_board(game, cx, cy)) {
            return "ERR BOUNDS";
        }
        if (marks.count(cy * game.width + cx) > 0) {
            return "ERR COLLISION";
        }
    }
    return "OK";
}

int target_hit_count(const Game &game,
                     const std::vector<std::pair<int, int> > &cells) {
    int total = 0;
    for (std::size_t index = 0; index < cells.size(); ++index) {
        int x = cells[index].first;
        int y = cells[index].second;
        if (in_board(game, x, y) &&
            game.target[static_cast<std::size_t>(y)]
                       [static_cast<std::size_t>(x)]) {
            total += 1;
        }
    }
    return total;
}

std::map<int, Piece> clone_piece_map(const std::map<int, Piece> &pieces) {
    std::map<int, Piece> copied;
    for (std::map<int, Piece>::const_iterator it = pieces.begin();
         it != pieces.end(); ++it) {
        copied[it->first] = it->second.clone();
    }
    return copied;
}
