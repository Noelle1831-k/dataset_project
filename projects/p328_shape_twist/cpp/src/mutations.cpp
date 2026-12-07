#include "app.hpp"

using namespace std;

namespace app {

string registerPiece(Engine &engine, const string &id, const string &kind,
                     int rot, int flip) {
    if (findPiece(engine, id) != nullptr) {
        return "PIECE";
    }
    Piece piece;
    piece.id = id;
    piece.kind = kind;
    piece.rot = rot;
    piece.flip = flip;
    piece.cells = orientCells(kind, rot, flip);
    piece.placed = false;
    engine.pieces.push_back(piece);
    return "";
}

string placementError(const Engine &engine,
                      const vector<pair<int, int>> &cells,
                      int anchorX, int anchorY) {
    for (size_t index = 0; index < cells.size(); index += 1) {
        int cx = anchorX + cells[index].first;
        int cy = anchorY + cells[index].second;
        if (!inBounds(engine, cx, cy)) {
            return "BOUNDS";
        }
        if (!isTarget(engine, cx, cy)) {
            return "MISFIT";
        }
    }
    for (size_t index = 0; index < cells.size(); index += 1) {
        int cx = anchorX + cells[index].first;
        int cy = anchorY + cells[index].second;
        if (!isFree(engine, cx, cy)) {
            return "OCCUPIED";
        }
    }
    return "";
}

bool placePiece(Engine &engine, const string &id, int anchorX, int anchorY,
                string &error) {
    Piece *piece = findPiece(engine, id);
    if (piece == nullptr) {
        error = "PLACE";
        return false;
    }
    if (piece->placed) {
        error = "PLACED";
        return false;
    }
    string problem = placementError(engine, piece->cells, anchorX, anchorY);
    if (!problem.empty()) {
        error = problem;
        return false;
    }
    vector<pair<int, int>> covered;
    for (size_t index = 0; index < piece->cells.size(); index += 1) {
        int cx = anchorX + piece->cells[index].first;
        int cy = anchorY + piece->cells[index].second;
        engine.occupied[cy][cx] = true;
        covered.push_back(make_pair(cx, cy));
    }
    piece->placed = true;
    recordPlace(engine, id, covered);
    error = "";
    return true;
}

}  // namespace app
