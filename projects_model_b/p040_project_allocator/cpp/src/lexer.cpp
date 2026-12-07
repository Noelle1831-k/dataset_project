#include "common.hpp"

using namespace std;

namespace engine {

vector<string> lex_tokenize(const string &raw) {
    vector<string> tokens;
    istringstream stream(raw);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string lex_command(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return command;
}

bool lex_valid_name(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    auto alpha = [](char ch) {
        return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    };
    if (!alpha(text[0])) {
        return false;
    }
    for (size_t i = 1; i < text.size(); ++i) {
        char ch = text[i];
        if (!alpha(ch) && !(ch >= '0' && ch <= '9') && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size() || text.size() - start > 10) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        value = value * 10 + (text[i] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool lex_collect_args(const vector<string> &tokens,
                      const set<string> &allowed,
                      map<string, string> &out) {
    out.clear();
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string &token = tokens[i];
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split == token.size() - 1 ||
            token.find('=', split + 1) != string::npos) {
            return false;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (allowed.count(key) == 0 || out.count(key) != 0) {
            return false;
        }
        out[key] = value;
    }
    return true;
}

bool lex_require(const map<string, string> &args,
                 const vector<string> &required) {
    for (const string &key : required) {
        if (args.count(key) == 0) {
            return false;
        }
    }
    return true;
}

} // namespace engine
