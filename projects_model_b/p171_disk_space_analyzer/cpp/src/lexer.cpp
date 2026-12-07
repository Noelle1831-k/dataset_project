#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        const size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool engine::lex_size(const string &token, i64 &value) {
    if (token.empty()) {
        return false;
    }
    i64 candidate = 0;
    for (char ch : token) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        const i64 digit = static_cast<i64>(ch - '0');
        if (candidate > (MAX_SIZE - digit) / 10) {
            return false;
        }
        candidate = candidate * 10 + digit;
    }
    value = candidate;
    return true;
}

bool engine::lex_kind(const string &token, string &kind) {
    if (token.empty()) {
        return false;
    }
    kind.clear();
    for (char ch : token) {
        kind.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return kind == "FILE" || kind == "DIR";
}

bool engine::lex_path(const string &token) {
    if (token.empty() || token.size() > 120) {
        return false;
    }
    for (char ch : token) {
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}
