#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::splitTokens(const string& line) {
    vector<string> parts;
    string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool engine::parseUint(const string& token, i64& value) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    i64 parsed = 0;
    for (char ch : token) {
        parsed = parsed * 10 + (ch - '0');
        if (parsed > kMaxInt) {
            return false;
        }
    }
    value = parsed;
    return true;
}

static bool wordToken(const string& token, size_t max_len, bool allow_underscore) {
    if (token.empty() || token.size() > max_len) {
        return false;
    }
    for (char ch : token) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '-' && !(allow_underscore && ch == '_')) {
            return false;
        }
    }
    return true;
}

bool engine::validIdent(const string& token) {
    return wordToken(token, 16, true);
}

bool engine::validName(const string& token) {
    return wordToken(token, 24, true);
}

bool engine::normalizeRegion(const string& token, string& region) {
    if (!wordToken(token, 8, false) || token.size() < 2) {
        return false;
    }
    region = token;
    for (char& ch : region) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return true;
}

bool engine::parseKV(const string& token, string& key, string& value) {
    size_t cut = token.find('=');
    if (cut == string::npos || cut == 0 || cut + 1 >= token.size()) {
        return false;
    }
    if (token.find('=', cut + 1) != string::npos) {
        return false;
    }
    key = token.substr(0, cut);
    value = token.substr(cut + 1);
    for (char& ch : key) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return true;
}

bool engine::parseEnum(const string& token, const vector<string>& allowed, string& value) {
    value = token;
    for (char& ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return find(allowed.begin(), allowed.end(), value) != allowed.end();
}

string engine::upperWord(const string& token) {
    string value = token;
    for (char& ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return value;
}
