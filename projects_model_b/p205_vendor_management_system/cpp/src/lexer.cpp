#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const string NAME_ALPHABET =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const string ID_ALPHABET = NAME_ALPHABET + "_-";
const string CELL_ALPHABET = ID_ALPHABET + ".:@";
const i64 INT_LIMIT = 1000000000000LL;

bool allowedChars(const string &text, int maxLen, const string &alphabet) {
    if (text.empty() || static_cast<int>(text.size()) > maxLen) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        if (alphabet.find(text[index]) == string::npos) {
            return false;
        }
    }
    return true;
}

bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

}  // namespace

string engine::trimLine(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isSpaceChar(line[begin])) {
        ++begin;
    }
    while (end > begin && isSpaceChar(line[end - 1])) {
        --end;
    }
    return line.substr(begin, end - begin);
}

vector<string> engine::splitWords(const string &line) {
    vector<string> out;
    string current;
    for (size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (isSpaceChar(ch)) {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    return out;
}

bool engine::validCell(const string &text, int maxLen) {
    return allowedChars(text, maxLen, CELL_ALPHABET);
}

bool engine::validIdent(const string &text, int maxLen) {
    return allowedChars(text, maxLen, ID_ALPHABET);
}

bool engine::decodeInt(const string &text, i64 low, i64 high, i64 &out) {
    out = 0;
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    size_t digits = text.size() - start;
    if (digits == 0 || digits > 13) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        value = value * 10 + static_cast<i64>(text[index] - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

Token engine::tokenize(const string &line) {
    Token tok;
    vector<string> words = splitWords(line);
    if (words.empty()) {
        return tok;
    }
    tok.cmd = words[0];
    for (size_t index = 0; index < tok.cmd.size(); ++index) {
        tok.cmd[index] = static_cast<char>(toupper(static_cast<unsigned char>(tok.cmd[index])));
    }
    for (size_t index = 1; index < words.size(); ++index) {
        size_t at = words[index].find('=');
        if (at == string::npos) {
            tok.pos.push_back(words[index]);
            continue;
        }
        if (at == 0 || at + 1 >= words[index].size()) {
            tok.pos.push_back(words[index]);
            continue;
        }
        string key = words[index].substr(0, at);
        for (size_t pos = 0; pos < key.size(); ++pos) {
            key[pos] = static_cast<char>(tolower(static_cast<unsigned char>(key[pos])));
        }
        if (tok.kv.find(key) != tok.kv.end()) {
            tok.duplicateKey = true;
            return tok;
        }
        tok.kv[key] = words[index].substr(at + 1);
    }
    return tok;
}
