#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::lex_line(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index >= line.size()) break;
        const size_t start = index;
        while (index < line.size() &&
               !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool engine::parse_bounded(const string &token, i64 low, i64 high, i64 &out) {
    if (token.empty() || token.size() > 5) return false;
    for (char ch : token) {
        if (ch < '0' || ch > '9') return false;
    }
    const i64 value = stoll(token);
    if (value < low || value > high) return false;
    out = value;
    return true;
}

bool engine::valid_id(const string &token) {
    if (token.empty() || token.size() > 20) return false;
    for (char ch : token) {
        const bool ok = (ch >= 'A' && ch <= 'Z') ||
                        (ch >= 'a' && ch <= 'z') ||
                        (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) return false;
    }
    return true;
}

bool engine::valid_zone(const string &token) {
    if (token.empty() || token.size() > 12) return false;
    for (char ch : token) {
        if (ch < 'A' || ch > 'Z') return false;
    }
    return true;
}
