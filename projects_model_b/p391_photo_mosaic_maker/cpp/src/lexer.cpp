#include "common.hpp"

using namespace std;

namespace engine {

vector<string> tokenize(const string& line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() &&
               isspace(static_cast<unsigned char>(line[pos])) != 0) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() &&
               isspace(static_cast<unsigned char>(line[pos])) == 0) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool isIdent(const string& token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        const char ch = token[i];
        const bool alpha = (ch >= 'a' && ch <= 'z') ||
                           (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool decodeUint(const string& token, i64& out) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    i64 value = 0;
    for (size_t i = 0; i < token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(token[i] - '0');
    }
    out = value;
    return true;
}

bool decodeBounded(const string& token, i64 low, i64 high, i64& out) {
    i64 value = 0;
    if (!decodeUint(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool decodeColour(const string& token, int& out) {
    i64 value = 0;
    if (!decodeBounded(token, 0, 255, value)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool decodeMode(const string& token, int& out) {
    if (token == "LUMA") {
        out = kModeLuma;
        return true;
    }
    if (token == "RGB") {
        out = kModeRgb;
        return true;
    }
    if (token == "MIX") {
        out = kModeMix;
        return true;
    }
    return false;
}

bool decodeTileArgs(const vector<string>& args, TileSpec& out) {
    if (args.size() != 4) {
        return false;
    }
    TileSpec spec;
    if (!decodeColour(args[0], spec.r) || !decodeColour(args[1], spec.g) ||
        !decodeColour(args[2], spec.b)) {
        return false;
    }
    if (!decodeBounded(args[3], 0, kMaxStock, spec.stock)) {
        return false;
    }
    out = spec;
    return true;
}

bool decodeGridArgs(const vector<string>& args, GridSpec& out) {
    if (args.size() != 2) {
        return false;
    }
    i64 cols = 0;
    i64 rows = 0;
    if (!decodeBounded(args[0], 1, kMaxSide, cols)) {
        return false;
    }
    if (!decodeBounded(args[1], 1, kMaxSide, rows)) {
        return false;
    }
    const int c = static_cast<int>(cols);
    const int r = static_cast<int>(rows);
    if (!validGrid(c, r)) {
        return false;
    }
    out.cols = c;
    out.rows = r;
    return true;
}

WindowSpec decodeWindow(const vector<string>& args) {
    WindowSpec spec;
    if (args.size() != 6 && args.size() != 7) {
        spec.error = "ARG";
        return spec;
    }
    for (int i = 0; i < 6; i += 1) {
        if (!decodeColour(args[static_cast<size_t>(i)], spec.bounds[i])) {
            spec.error = "ARG";
            return spec;
        }
    }
    if (spec.bounds[0] > spec.bounds[3] || spec.bounds[1] > spec.bounds[4] ||
        spec.bounds[2] > spec.bounds[5]) {
        spec.error = "RANGE";
        return spec;
    }
    if (args.size() == 7) {
        i64 top = 0;
        if (!decodeBounded(args[6], 1, kMaxTop, top)) {
            spec.error = "ARG";
            return spec;
        }
        spec.top = static_cast<int>(top);
    }
    spec.ok = true;
    return spec;
}

bool decodeRollback(const vector<string>& args, i64& out) {
    if (args.size() != 2) {
        return false;
    }
    return decodeBounded(args[1], 1, kMaxRollback, out);
}

}  // namespace engine
