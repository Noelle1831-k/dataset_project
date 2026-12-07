#include "common.hpp"

namespace engine {
using namespace std;

vector<string> tokenize_line(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Status decode_int(const string& text, i64 lo, i64 hi, i64& out) {
    if (text.empty()) {
        return Status::BadArg;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index == text.size()) {
        return Status::BadArg;
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return Status::BadArg;
        }
        int digit = ch - '0';
        if (value > (static_cast<i64>(INT_LIMIT) + 1 - digit) / 10) {
            return Status::BadArg;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

Status decode_pair(const string& text, i64 lo, i64 hi, Pos& out) {
    size_t comma = text.find(',');
    if (comma == string::npos || text.find(',', comma + 1) != string::npos) {
        return Status::BadArg;
    }
    i64 first = 0;
    i64 second = 0;
    if (decode_int(text.substr(0, comma), lo, hi, first) != Status::Ok) {
        return Status::BadArg;
    }
    if (decode_int(text.substr(comma + 1), lo, hi, second) != Status::Ok) {
        return Status::BadArg;
    }
    out = Pos(static_cast<int>(first), static_cast<int>(second));
    return Status::Ok;
}

bool parse_kv(const vector<string>& tokens, const vector<string>& allowed,
              const vector<string>& required, map<string, string>& out) {
    out.clear();
    for (const string& token : tokens) {
        size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size()) {
            return false;
        }
        string key = token.substr(0, equal);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            return false;
        }
        if (out.count(key) != 0) {
            return false;
        }
        out[key] = token.substr(equal + 1);
    }
    for (const string& key : required) {
        if (out.count(key) == 0) {
            return false;
        }
    }
    return true;
}
}
