#include "app.hpp"

using namespace std;

namespace app {

RectStats scanRect(const Engine &engine, int x1, int y1, int x2, int y2) {
    RectStats stats;
    stats.targets = 0;
    stats.covered = 0;
    stats.free = 0;
    int y = y1;
    while (y <= y2) {
        int x = x1;
        while (x <= x2) {
            if (isTarget(engine, x, y)) {
                stats.targets += 1;
                if (engine.occupied[y][x]) {
                    stats.covered += 1;
                }
            } else if (!engine.occupied[y][x]) {
                stats.free += 1;
            }
            x += 1;
        }
        y += 1;
    }
    stats.gaps = stats.targets - stats.covered;
    if (stats.targets > 0) {
        stats.covBp = stats.covered * 10000 / stats.targets;
    } else {
        stats.covBp = 0;
    }
    return stats;
}

}  // namespace app
