#include "app.hpp"

namespace {
const int MAX_PIECES = 50;
}

std::string add_piece(Game &game, int id, char kind, int size) {
    if (game.pieces.find(id) != game.pieces.end()) {
        return "ERR DUPLICATE";
    }
    if (static_cast<int>(game.pieces.size()) >= MAX_PIECES) {
        return "ERR LIMIT";
    }
    record_snapshot(game, "ADD");
    game.pieces.insert(std::make_pair(id, Piece(id, kind, size, 0, false, 0, 0)));
    return "OK ADD " + std::to_string(id);
}

std::string place_piece(Game &game, int id, int x, int y) {
    std::map<int, Piece>::iterator it = game.pieces.find(id);
    if (it == game.pieces.end()) {
        return "ERR MISSING";
    }
    Piece &piece = it->second;
    std::string check = validate_placement(game, piece, x, y, piece.rot);
    if (check != "OK") {
        return check;
    }
    std::vector<std::pair<int, int> > prospective;
    std::vector<std::pair<int, int> > local =
        shape_cells(piece.kind, piece.size, piece.rot);
    for (std::size_t index = 0; index < local.size(); ++index) {
        prospective.push_back(std::make_pair(x + local[index].first,
                                             y + local[index].second));
    }
    int covered = target_hit_count(game, prospective);
    record_snapshot(game, "PLACE");
    piece.placed = true;
    piece.x = x;
    piece.y = y;
    return "OK PLACE " + std::to_string(id) +
           " covered=" + std::to_string(covered);
}

std::string rotate_piece(Game &game, int id) {
    std::map<int, Piece>::iterator it = game.pieces.find(id);
    if (it == game.pieces.end()) {
        return "ERR MISSING";
    }
    Piece &piece = it->second;
    int new_rot = (piece.rot + 1) % 4;
    if (piece.placed) {
        std::string check =
            validate_placement(game, piece, piece.x, piece.y, new_rot);
        if (check != "OK") {
            return check;
        }
    }
    record_snapshot(game, "ROTATE");
    piece.rot = new_rot;
    return "OK ROTATE " + std::to_string(id) +
           " rot=" + std::to_string(new_rot);
}

std::string remove_piece(Game &game, int id) {
    if (game.pieces.find(id) == game.pieces.end()) {
        return "ERR MISSING";
    }
    record_snapshot(game, "REMOVE");
    game.pieces.erase(id);
    return "OK REMOVE " + std::to_string(id);
}

int placed_count(const Game &game) {
    int total = 0;
    for (std::map<int, Piece>::const_iterator it = game.pieces.begin();
         it != game.pieces.end(); ++it) {
        if (it->second.placed) {
            total += 1;
        }
    }
    return total;
}
