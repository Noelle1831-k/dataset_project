#include "common.hpp"

namespace engine {
using namespace std;

bool lex_is_track_id(const string& value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    if (!isalpha(static_cast<unsigned char>(value[0]))) {
        return false;
    }
    for (size_t i = 1; i < value.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(value[i]);
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const string& text, i64 low, i64 high, i64& out, Status& status) {
    if (text.empty()) {
        status = Status::BadArg;
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            status = Status::BadArg;
            return false;
        }
        if (value > 100000) {
            status = Status::BadArg;
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) {
        status = Status::BadArg;
        return false;
    }
    out = value;
    status = Status::Ok;
    return true;
}

bool lex_decode(const vector<string>& tokens, const vector<string>& allowed,
                const vector<string>& required, Args& out, Status& status) {
    for (const string& token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size()) {
            status = Status::Syntax;
            return false;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (value.find('=') != string::npos) {
            status = Status::Syntax;
            return false;
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            status = Status::Syntax;
            return false;
        }
        if (out.count(key) != 0) {
            status = Status::Syntax;
            return false;
        }
        out[key] = value;
    }
    for (const string& key : required) {
        if (out.count(key) == 0) {
            status = Status::BadArg;
            return false;
        }
    }
    status = Status::Ok;
    return true;
}
}
