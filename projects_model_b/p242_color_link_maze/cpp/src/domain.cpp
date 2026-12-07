#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const char *COLOR_NAMES[] = {"RED", "BLUE", "GREEN", "YELLOW"};
}

optional<int> engine::parseColor(const string &token) {
    string upper = token;
    for (char &ch : upper) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (int i = 0; i < 4; ++i) {
        if (upper == COLOR_NAMES[i]) return i;
    }
    return nullopt;
}

string engine::colorName(int code) {
    if (code >= 0 && code < 4) return COLOR_NAMES[code];
    return "?";
}

Block engine::makeBlock(int id, int color, int row, int col) {
    return Block{id, color, row, col};
}

Link engine::makeLink(int first, int second, int color) {
    int lo = min(first, second);
    int hi = max(first, second);
    return Link{lo, hi, color};
}

bool engine::adjacent(const Block &first, const Block &second) {
    return abs(first.row - second.row) + abs(first.col - second.col) == 1;
}

bool engine::inBounds(int row, int col, int width, int height) {
    return row >= 0 && col >= 0 && row < height && col < width;
}

bool engine::blockLess(const Block &left, const Block &right) {
    if (left.color != right.color) return left.color < right.color;
    if (left.row != right.row) return left.row < right.row;
    if (left.col != right.col) return left.col < right.col;
    return left.id < right.id;
}
