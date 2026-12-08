#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::splitLine(const string &line) {
    vector<string> parts;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
            ++pos;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
            ++pos;
        }
        parts.push_back(line.substr(start, pos - start));
    }
    return parts;
}

bool engine::decodeId(const string &token, string &out) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (char ch : token) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    out = token;
    return true;
}

bool engine::decodeStyle(const string &token, string &out) {
    if (STYLE_BONUS.find(token) == STYLE_BONUS.end()) {
        return false;
    }
    out = token;
    return true;
}

bool engine::decodeShape(const string &token, string &out) {
    if (find(SHAPE_KINDS.begin(), SHAPE_KINDS.end(), token) == SHAPE_KINDS.end()) {
        return false;
    }
    out = token;
    return true;
}

bool engine::decodeColor(const string &token, string &out) {
    if (token.size() != 6) {
        return false;
    }
    for (char ch : token) {
        if (!isxdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    out = token;
    for (char &ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return true;
}

StatusCode engine::parseNumber(const string &token, int low, int high, int &out) {
    if (token.empty()) {
        return StatusCode::BadInt;
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return StatusCode::BadInt;
        }
    }
    if (token.size() > 9) {
        return StatusCode::Range;
    }
    long long value = stoll(token);
    if (value < low || value > high) {
        return StatusCode::Range;
    }
    out = static_cast<int>(value);
    return StatusCode::Ok;
}
