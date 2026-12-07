#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const size_t MAX_TOKENS = 16;
const i64 INT_LIMIT = 1000000;
}

Tokens engine::tokenize(const string &line) {
    Tokens tokens;
    istringstream stream(line);
    string tok;
    while (stream >> tok) {
        if (tokens.size() >= MAX_TOKENS) {
            break;
        }
        tokens.push_back(tok);
    }
    return tokens;
}

bool engine::is_comment(const Tokens &tokens) {
    return !tokens.empty() && tokens[0][0] == '#';
}

bool engine::split_pairs(const Tokens &tokens, string &command, Pairs &pairs) {
    if (tokens.empty()) {
        return false;
    }
    command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(ch));
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string &tok = tokens[i];
        size_t cut = tok.find('=');
        if (cut == string::npos || cut == 0 || cut == tok.size() - 1) {
            return false;
        }
        string key = tok.substr(0, cut);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(ch));
        }
        pairs.push_back(make_pair(key, tok.substr(cut + 1)));
    }
    return true;
}

bool engine::decode_int(const string &raw, i64 &out) {
    if (raw.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        pos = 1;
    }
    if (pos >= raw.size()) {
        return false;
    }
    i64 value = 0;
    for (size_t i = pos; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
        if (value > INT_LIMIT) {
            return false;
        }
        value = value * 10 + (raw[i] - '0');
    }
    if (value > INT_LIMIT) {
        return false;
    }
    out = negative ? -value : value;
    return true;
}

bool engine::decode_ident(const string &raw, string &out) {
    if (raw.empty() || raw.size() > 16) {
        return false;
    }
    for (char ch : raw) {
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = raw;
    return true;
}

bool engine::decode_cell(const string &raw, int &x, int &y) {
    size_t cut = raw.find(',');
    if (cut == string::npos || cut == 0 || cut == raw.size() - 1) {
        return false;
    }
    i64 left = 0;
    i64 right = 0;
    if (!decode_int(raw.substr(0, cut), left) || !decode_int(raw.substr(cut + 1), right)) {
        return false;
    }
    x = static_cast<int>(left);
    y = static_cast<int>(right);
    return true;
}

const string *engine::lookup(const Pairs &pairs, const string &key) {
    const string *found = nullptr;
    for (const auto &entry : pairs) {
        if (entry.first == key) {
            found = &entry.second;
        }
    }
    return found;
}

bool engine::reject_unknown(const Pairs &pairs, const vector<string> &allowed) {
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return true;
        }
    }
    return false;
}
