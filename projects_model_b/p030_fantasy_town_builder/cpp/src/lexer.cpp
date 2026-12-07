#include "common.hpp"

using namespace std;
using namespace engine;

Line engine::lex_split(const string& raw) {
    Line line;
    istringstream stream(raw);
    string token;
    if (!(stream >> token)) {
        return line;
    }
    for (char& ch : token) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    line.command = token;
    while (stream >> token) {
        line.tokens.push_back(token);
    }
    return line;
}

bool engine::lex_pairs(const vector<string>& tokens, map<string, string>& out) {
    out.clear();
    for (const string& token : tokens) {
        const size_t cut = token.find('=');
        if (cut == string::npos || cut == 0 || cut + 1 >= token.size()) {
            return false;
        }
        const string key = token.substr(0, cut);
        for (char ch : key) {
            if (!isalpha(static_cast<unsigned char>(ch))) {
                return false;
            }
        }
        string lower = key;
        for (char& ch : lower) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (out.find(lower) != out.end()) {
            return false;
        }
        out[lower] = token.substr(cut + 1);
    }
    return true;
}

bool engine::lex_int(const string& text, i64& out) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size() || text.size() - start > 12) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return false;
        }
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        value = value * 10 + (text[index] - '0');
    }
    out = start == 1 ? -value : value;
    return true;
}

bool engine::lex_id(const string& text, string& out) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    out = text;
    return true;
}

bool engine::lex_type(const string& text, string& out) {
    string lower = text;
    for (char& ch : lower) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (lower != "shop" && lower != "tavern" && lower != "tower" &&
        lower != "park" && lower != "shrine") {
        return false;
    }
    out = lower;
    return true;
}

bool engine::lex_extra(const map<string, string>& args, const set<string>& allowed,
                       string& error) {
    for (const auto& entry : args) {
        if (allowed.find(entry.first) == allowed.end()) {
            error = "ERR UNKNOWN_ARG key=" + entry.first;
            return false;
        }
    }
    return true;
}
