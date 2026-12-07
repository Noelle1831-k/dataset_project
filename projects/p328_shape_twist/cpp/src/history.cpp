#include "app.hpp"

using namespace std;

namespace app {

void recordPlace(Engine &engine, const string &id,
                 const vector<pair<int, int>> &cells) {
    Record entry;
    entry.id = id;
    entry.cells = cells;
    engine.history.push_back(entry);
}

int historyDepth(const Engine &engine) {
    return static_cast<int>(engine.history.size());
}

bool undoSteps(Engine &engine, int steps, int *left) {
    if (steps < 1 || steps > static_cast<int>(engine.history.size())) {
        return false;
    }
    int done = 0;
    while (done < steps) {
        Record entry = engine.history.back();
        engine.history.pop_back();
        Piece *piece = findPiece(engine, entry.id);
        if (piece != nullptr) {
            piece->placed = false;
        }
        for (size_t index = 0; index < entry.cells.size(); index += 1) {
            int cx = entry.cells[index].first;
            int cy = entry.cells[index].second;
            engine.occupied[cy][cx] = false;
        }
        done += 1;
    }
    *left = static_cast<int>(engine.history.size());
    return true;
}

}  // namespace app
