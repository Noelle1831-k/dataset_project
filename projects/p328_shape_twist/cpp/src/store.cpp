#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

static vector<pair<int, int>> baseCells(const string &kind) {
    vector<pair<int, int>> base;
    if (kind == "S") {
        base.push_back(make_pair(0, 0));
        base.push_back(make_pair(1, 0));
        base.push_back(make_pair(0, 1));
        base.push_back(make_pair(1, 1));
    } else if (kind == "T") {
        base.push_back(make_pair(0, 0));
        base.push_back(make_pair(1, 0));
        base.push_back(make_pair(2, 0));
        base.push_back(make_pair(0, 1));
        base.push_back(make_pair(0, 2));
    } else {
        base.push_back(make_pair(1, 0));
        base.push_back(make_pair(0, 1));
        base.push_back(make_pair(1, 1));
        base.push_back(make_pair(2, 1));
        base.push_back(make_pair(1, 2));
    }
    return base;
}

vector<pair<int, int>> orientCells(const string &kind, int rot, int flip) {
    vector<pair<int, int>> out;
    vector<pair<int, int>> base = baseCells(kind);
    for (size_t index = 0; index < base.size(); index += 1) {
        int x = flip == 1 ? -base[index].first : base[index].first;
        int y = base[index].second;
        int step = 0;
        while (step < rot) {
            int nextX = y;
            int nextY = -x;
            x = nextX;
            y = nextY;
            step += 1;
        }
        out.push_back(make_pair(x, y));
    }
    int minX = out[0].first;
    int minY = out[0].second;
    for (size_t index = 1; index < out.size(); index += 1) {
        minX = min(minX, out[index].first);
        minY = min(minY, out[index].second);
    }
    for (size_t index = 0; index < out.size(); index += 1) {
        out[index].first -= minX;
        out[index].second -= minY;
    }
    sort(out.begin(), out.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.second != b.second) {
            return a.second < b.second;
        }
        return a.first < b.first;
    });
    return out;
}

vector<vector<bool>> buildMask(int width, int height, const string &mask) {
    vector<vector<bool>> grid;
    for (int y = 0; y < height; y += 1) {
        vector<bool> row;
        for (int x = 0; x < width; x += 1) {
            bool keep = false;
            if (mask == "FULL") {
                keep = true;
            } else if (mask == "RING") {
                keep = x == 0 || y == 0 || x == width - 1 || y == height - 1;
            } else if (mask == "DIAG") {
                keep = x == y;
            } else if (mask == "CORNER") {
                keep = (x == 0 || x == width - 1) && (y == 0 || y == height - 1);
            } else if (mask == "HALF") {
                keep = x >= width / 2;
            }
            row.push_back(keep);
        }
        grid.push_back(row);
    }
    return grid;
}

Engine createEngine(int width, int height, const string &mask) {
    Engine engine;
    engine.w = width;
    engine.h = height;
    engine.mask = mask;
    engine.target = buildMask(width, height, mask);
    engine.occupied.assign(height, vector<bool>(width, false));
    return engine;
}

bool inBounds(const Engine &engine, int x, int y) {
    return x >= 0 && y >= 0 && x < engine.w && y < engine.h;
}

bool isTarget(const Engine &engine, int x, int y) {
    if (!inBounds(engine, x, y)) {
        return false;
    }
    return engine.target[y][x];
}

bool isFree(const Engine &engine, int x, int y) {
    if (!inBounds(engine, x, y)) {
        return false;
    }
    return !engine.occupied[y][x];
}

int targetCount(const Engine &engine) {
    int total = 0;
    for (int y = 0; y < engine.h; y += 1) {
        for (int x = 0; x < engine.w; x += 1) {
            if (engine.target[y][x]) {
                total += 1;
            }
        }
    }
    return total;
}

int coveredCount(const Engine &engine) {
    int total = 0;
    for (int y = 0; y < engine.h; y += 1) {
        for (int x = 0; x < engine.w; x += 1) {
            if (engine.occupied[y][x]) {
                total += 1;
            }
        }
    }
    return total;
}

Piece *findPiece(Engine &engine, const string &id) {
    for (size_t index = 0; index < engine.pieces.size(); index += 1) {
        if (engine.pieces[index].id == id) {
            return &engine.pieces[index];
        }
    }
    return nullptr;
}

}  // namespace app
