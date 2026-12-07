#include "common.hpp"

using namespace std;
using namespace engine;

static const size_t ID_MAX = 16;
static const size_t LABEL_MAX = 16;
static const i64 COORD_MIN = -100000;
static const i64 COORD_MAX = 100000;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::is_identifier(const string &text) {
    if (text.empty() || text.size() > ID_MAX) {
        return false;
    }
    for (char ch : text) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool engine::is_label(const string &text) {
    if (text.empty() || text.size() > LABEL_MAX) {
        return false;
    }
    bool first = (text[0] >= 'a' && text[0] <= 'z') ||
                 (text[0] >= 'A' && text[0] <= 'Z');
    if (!first) {
        return false;
    }
    for (char ch : text) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

Decoded engine::decode_int(const string &token, i64 low, i64 high) {
    Decoded out;
    size_t pos = 0;
    bool negative = false;
    if (token.empty()) {
        out.error = "TYPE";
        return out;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        pos = 1;
    }
    if (pos == token.size()) {
        out.error = "TYPE";
        return out;
    }
    i64 limit = std::max(std::llabs(low), std::llabs(high));
    i64 value = 0;
    bool huge = false;
    for (; pos < token.size(); ++pos) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            out.error = "TYPE";
            return out;
        }
        if (!huge) {
            value = value * 10 + (ch - '0');
            if (value > limit) {
                huge = true;
            }
        }
    }
    if (huge) {
        out.error = "RANGE";
        return out;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        out.error = "RANGE";
        return out;
    }
    out.value = value;
    return out;
}

Decoded engine::decode_coord(const string &token) {
    return decode_int(token, COORD_MIN, COORD_MAX);
}
