#include "app.h"

ScanResult scan_rect(const Engine *engine, int x1, int y1, int x2, int y2) {
    ScanResult result;
    result.targets = 0;
    result.covered = 0;
    result.gaps = 0;
    result.free_cells = 0;
    result.cov_bp = 0;
    int y = y1;
    while (y <= y2) {
        int x = x1;
        while (x <= x2) {
            if (is_target(engine, x, y)) {
                result.targets++;
                if (engine->occupied[y * engine->width + x] != 0) {
                    result.covered++;
                }
            } else if (engine->occupied[y * engine->width + x] == 0) {
                result.free_cells++;
            }
            x++;
        }
        y++;
    }
    result.gaps = result.targets - result.covered;
    if (result.targets > 0) {
        result.cov_bp = result.covered * 10000 / result.targets;
    }
    return result;
}
