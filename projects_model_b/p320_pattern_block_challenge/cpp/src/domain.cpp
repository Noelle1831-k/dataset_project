#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static vector<pair<int, int>> normalize(const vector<pair<int, int>>& cells) {
    int minRow = cells.front().first;
    int minCol = cells.front().second;
    for (const auto& cell : cells) {
        minRow = min(minRow, cell.first);
        minCol = min(minCol, cell.second);
    }
    vector<pair<int, int>> result;
    for (const auto& cell : cells) result.push_back({cell.first - minRow, cell.second - minCol});
    return result;
}

bool kindExists(const string& kind) {
    return kind == "tri" || kind == "rhom" || kind == "trap" || kind == "hex";
}

int kindArea(const string& kind) {
    if (kind == "tri") return 1;
    if (kind == "rhom") return 2;
    if (kind == "trap") return 3;
    return 6;
}

int levelRows(int level) { return 4 + (level - 1) / 3; }
int levelCols(int level) { return 4 + (level - 1) % 3; }

vector<pair<int, int>> rotateOffsets(const string& kind, int rot) {
    vector<pair<int, int>> cells;
    if (kind == "tri") cells = {{0, 0}};
    else if (kind == "rhom") cells = {{0, 0}, {0, 1}};
    else if (kind == "trap") cells = {{0, 0}, {0, 1}, {1, 0}};
    else cells = {{0, 0}, {0, 1}, {0, 2}, {1, 0}, {1, 1}, {1, 2}};
    for (int step = 0; step < rot; step++) {
        int maxRow = cells.front().first;
        for (const auto& cell : cells) maxRow = max(maxRow, cell.first);
        vector<pair<int, int>> turned;
        for (const auto& cell : cells) turned.push_back({cell.second, maxRow - cell.first});
        cells = normalize(turned);
    }
    return cells;
}

vector<pair<int, int>> footprint(const string& kind, int rot, int row, int col) {
    vector<pair<int, int>> cells;
    for (const auto& offset : rotateOffsets(kind, rot)) {
        cells.push_back({row + offset.first, col + offset.second});
    }
    return cells;
}

bool isFit(const vector<pair<int, int>>& cells, int rows, int cols) {
    for (const auto& cell : cells) {
        if (cell.first < 0 || cell.first >= rows || cell.second < 0 || cell.second >= cols) return false;
    }
    return true;
}

pair<int, int> firstEmpty(int rows, int cols, const set<pair<int, int>>& occupied) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (occupied.find({row, col}) == occupied.end()) return {row, col};
        }
    }
    return {-1, -1};
}

Block makeBlock(int id, const string& kind, int rot, int row, int col, const string& status) {
    Block block;
    block.id = id;
    block.kind = kind;
    block.rot = rot;
    block.row = row;
    block.col = col;
    block.status = status;
    block.area = kindArea(kind);
    return block;
}

} // namespace engine
