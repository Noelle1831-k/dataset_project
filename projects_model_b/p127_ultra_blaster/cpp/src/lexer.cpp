#include "common.hpp"

using namespace std;

namespace engine {

static bool alphaWord(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
            return false;
        }
    }
    return true;
}

bool tokenize(const string &line, Tokenized &out) {
    string text = line;
    while (!text.empty() && (text.back() == '\r' || text.back() == '\n'
                             || text.back() == ' ' || text.back() == '\t')) {
        text.pop_back();
    }
    size_t start = 0;
    while (start < text.size() && (text[start] == ' ' || text[start] == '\t')) {
        start += 1;
    }
    text = text.substr(start);
    if (text.empty()) {
        return false;
    }
    vector<string> pieces;
    size_t cursor = 0;
    while (cursor < text.size()) {
        while (cursor < text.size() && (text[cursor] == ' ' || text[cursor] == '\t')) {
            cursor += 1;
        }
        size_t begin = cursor;
        while (cursor < text.size() && text[cursor] != ' ' && text[cursor] != '\t') {
            cursor += 1;
        }
        if (begin < cursor) {
            pieces.push_back(text.substr(begin, cursor - begin));
        }
    }
    out.command = pieces[0];
    transform(out.command.begin(), out.command.end(), out.command.begin(), ::toupper);
    if (!alphaWord(out.command)) {
        throw LexError("ERR SYNTAX");
    }
    out.args.clear();
    for (size_t index = 1; index < pieces.size(); index += 1) {
        const string &piece = pieces[index];
        size_t equals = 0;
        for (size_t pos = 0; pos < piece.size(); pos += 1) {
            if (piece[pos] == '=') {
                equals += 1;
            }
        }
        if (equals != 1) {
            throw LexError("ERR SYNTAX");
        }
        size_t split = piece.find('=');
        string key = piece.substr(0, split);
        string value = piece.substr(split + 1);
        transform(key.begin(), key.end(), key.begin(), ::tolower);
        if (!alphaWord(key) || value.empty() || out.args.count(key) != 0) {
            throw LexError("ERR SYNTAX");
        }
        out.args[key] = value;
    }
    return true;
}

i64 intArg(const Args &args, const string &key, i64 fallback, i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) {
        return fallback;
    }
    const string &raw = found->second;
    if (raw.empty() || raw[0] == '+') {
        throw LexError("ERR ARG " + key);
    }
    size_t first = raw[0] == '-' ? 1 : 0;
    if (first == raw.size()) {
        throw LexError("ERR ARG " + key);
    }
    for (size_t index = first; index < raw.size(); index += 1) {
        if (raw[index] < '0' || raw[index] > '9') {
            throw LexError("ERR ARG " + key);
        }
    }
    i64 value = stoll(raw);
    if (value < low || value > high) {
        throw LexError("ERR ARG " + key);
    }
    return value;
}

string stringArg(const Args &args, const string &key, const string &fallback) {
    auto found = args.find(key);
    string value = found == args.end() ? fallback : found->second;
    if (value.empty()) {
        throw LexError("ERR ARG " + key);
    }
    return value;
}

string choiceArg(const Args &args, const string &key, const string &fallback,
                 const vector<string> &allowed) {
    auto found = args.find(key);
    string value = found == args.end() ? fallback : found->second;
    transform(value.begin(), value.end(), value.begin(), ::tolower);
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        throw LexError("ERR ARG " + key);
    }
    return value;
}

void noExtraArgs(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw LexError("ERR ARG " + entry.first);
        }
    }
}

}  // namespace engine
