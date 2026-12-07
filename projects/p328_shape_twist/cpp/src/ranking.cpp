#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

int countFits(const Engine &engine, const vector<pair<int, int>> &cells,
              int *bestX, int *bestY) {
    int fits = 0;
    *bestX = -1;
    *bestY = -1;
    for (int y = 0; y < engine.h; y += 1) {
        for (int x = 0; x < engine.w; x += 1) {
            if (placementError(engine, cells, x, y).empty()) {
                fits += 1;
                if (*bestX < 0) {
                    *bestX = x;
                    *bestY = y;
                }
            }
        }
    }
    return fits;
}

RankResult rankCandidates(const Engine &engine, int limit) {
    RankResult result;
    result.candidates = 0;
    for (size_t index = 0; index < engine.pieces.size(); index += 1) {
        const Piece &piece = engine.pieces[index];
        if (piece.placed) {
            continue;
        }
        RankRow row;
        row.id = piece.id;
        row.kind = piece.kind;
        row.fits = countFits(engine, piece.cells, &row.bestX, &row.bestY);
        result.rows.push_back(row);
    }
    result.candidates = static_cast<int>(result.rows.size());
    sort(result.rows.begin(), result.rows.end(),
         [](const RankRow &a, const RankRow &b) {
             if (a.fits != b.fits) {
                 return a.fits > b.fits;
             }
             return a.id < b.id;
         });
    int shown = limit;
    if (shown > result.candidates) {
        shown = result.candidates;
    }
    result.rows.resize(static_cast<size_t>(shown));
    return result;
}

}  // namespace app
