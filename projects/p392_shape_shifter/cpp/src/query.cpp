#include "app.hpp"

std::vector<const Piece *> filtered_pieces(const Game &game, char kind,
                                           int placed_filter) {
    std::vector<const Piece *> result;
    for (std::map<int, Piece>::const_iterator it = game.pieces.begin();
         it != game.pieces.end(); ++it) {
        const Piece &piece = it->second;
        if (kind != '\0' && piece.kind != kind) {
            continue;
        }
        if (placed_filter != -1 && static_cast<int>(piece.placed) != placed_filter) {
            continue;
        }
        result.push_back(&piece);
    }
    return result;
}

int piece_hits(const Game &game, const Piece &piece) {
    if (!piece.placed) {
        return 0;
    }
    std::vector<std::pair<int, int> > cells = piece_cells(piece);
    int hit = 0;
    for (std::size_t index = 0; index < cells.size(); ++index) {
        int x = cells[index].first;
        int y = cells[index].second;
        if (in_board(game, x, y) &&
            game.target[static_cast<std::size_t>(y)]
                       [static_cast<std::size_t>(x)]) {
            hit += 1;
        }
    }
    return hit;
}

int target_total(const Game &game) {
    int total = 0;
    for (int y = 0; y < game.height; ++y) {
        for (int x = 0; x < game.width; ++x) {
            if (game.target[static_cast<std::size_t>(y)]
                           [static_cast<std::size_t>(x)]) {
                total += 1;
            }
        }
    }
    return total;
}

CoverageCounts coverage_counts(const Game &game) {
    CoverageCounts counts;
    counts.target = target_total(game);
    counts.covered = 0;
    counts.off = 0;
    counts.placed = 0;
    counts.area = 0;
    std::map<int, int> marks = occupied_map(game, 0);
    counts.area = static_cast<int>(marks.size());
    for (std::map<int, int>::const_iterator it = marks.begin();
         it != marks.end(); ++it) {
        int index = it->first;
        int y = index / game.width;
        int x = index % game.width;
        if (game.target[static_cast<std::size_t>(y)]
                       [static_cast<std::size_t>(x)]) {
            counts.covered += 1;
        } else {
            counts.off += 1;
        }
    }
    counts.placed = placed_count(game);
    return counts;
}

std::vector<std::string> board_rows(const Game &game) {
    std::map<int, int> marks = occupied_map(game, 0);
    std::vector<std::string> rows;
    for (int y = 0; y < game.height; ++y) {
        std::string row = "";
        for (int x = 0; x < game.width; ++x) {
            bool marked = marks.count(y * game.width + x) > 0;
            bool target = game.target[static_cast<std::size_t>(y)]
                                     [static_cast<std::size_t>(x)];
            if (marked && target) {
                row += "X";
            } else if (marked) {
                row += "o";
            } else if (target) {
                row += ".";
            } else {
                row += "-";
            }
        }
        rows.push_back(row);
    }
    return rows;
}

std::string format_piece(const Game &game, const Piece &piece) {
    int hit = piece.placed ? piece_hits(game, piece) : 0;
    std::string state = piece.placed ? "p=1" : "p=0";
    return "P " + std::to_string(piece.id) + " " +
           std::string(1, piece.kind) + " " + std::to_string(piece.size) +
           " rot=" + std::to_string(piece.rot) +
           " x=" + std::to_string(piece.x) +
           " y=" + std::to_string(piece.y) + " " + state +
           " hit=" + std::to_string(hit);
}

std::vector<std::string> state_lines(const Game &game) {
    CoverageCounts counts = coverage_counts(game);
    std::vector<std::string> lines;
    lines.push_back("STATE w=" + std::to_string(game.width) +
                    " h=" + std::to_string(game.height) +
                    " placed=" + std::to_string(counts.placed) +
                    " target=" + std::to_string(counts.target) +
                    " covered=" + std::to_string(counts.covered) +
                    " off=" + std::to_string(counts.off) +
                    " area=" + std::to_string(counts.area));
    std::vector<std::string> rows = board_rows(game);
    for (std::size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("ROW " + rows[index]);
    }
    lines.push_back("PIECES");
    std::vector<const Piece *> listed = filtered_pieces(game, '\0', -1);
    for (std::size_t index = 0; index < listed.size(); ++index) {
        lines.push_back(format_piece(game, *listed[index]));
    }
    lines.push_back("END");
    return lines;
}
