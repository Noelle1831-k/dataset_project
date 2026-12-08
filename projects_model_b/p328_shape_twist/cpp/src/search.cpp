#include "common.hpp"
using namespace std;
using namespace engine;

string engine::cellKey(int x, int y) {
    return to_string(x) + ":" + to_string(y);
}

vector<Shape> engine::sortShapes(vector<Shape> shapes) {
    sort(shapes.begin(), shapes.end(), [](const Shape &left, const Shape &right) {
        return left.id < right.id;
    });
    return shapes;
}

set<string> engine::collectCells(const vector<Shape> &shapes) {
    set<string> occupied;
    for (const Shape &shape : shapes) {
        for (const Cell &cell : shape.cells) {
            occupied.insert(cellKey(cell.first, cell.second));
        }
    }
    return occupied;
}

vector<string> engine::scanSilhouette(const vector<vector<int>> &mask) {
    vector<string> cells;
    for (int y = 0; y < static_cast<int>(mask.size()); ++y) {
        for (int x = 0; x < static_cast<int>(mask[static_cast<size_t>(y)].size()); ++x) {
            if (mask[static_cast<size_t>(y)][static_cast<size_t>(x)] == 1) {
                cells.push_back(cellKey(x, y));
            }
        }
    }
    return cells;
}

vector<Shape> engine::filterByKind(const vector<Shape> &shapes, char kind) {
    vector<Shape> selected;
    for (const Shape &shape : shapes) {
        if (shape.kind == kind) {
            selected.push_back(shape);
        }
    }
    return selected;
}

vector<Shape> engine::rankBySize(vector<Shape> shapes, int limit) {
    sort(shapes.begin(), shapes.end(), [](const Shape &left, const Shape &right) {
        if (left.n != right.n) {
            return left.n > right.n;
        }
        return left.id < right.id;
    });
    if (limit >= 0 && static_cast<int>(shapes.size()) > limit) {
        shapes.resize(static_cast<size_t>(limit));
    }
    return shapes;
}
