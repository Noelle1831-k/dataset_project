#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string engine::uppercase_copy(const string& text) {
    string upper = text;
    for (char& ch : upper) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return upper;
}

bool engine::decode_i64(const string& token, i64& value) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    if (token[0] == '-' || token[0] == '+') {
        return false;
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    value = stoll(token);
    return true;
}

Status engine::decode_bounded(const string& token, i64 low, i64 high,
                              i64& value) {
    i64 parsed = 0;
    if (!decode_i64(token, parsed) || parsed < low || parsed > high) {
        return Status::BadValue;
    }
    value = parsed;
    return Status::Ok;
}

bool engine::split_key_value(const string& token, string& key, string& value) {
    size_t at = token.find('=');
    if (at == string::npos || at == 0 || at + 1 >= token.size()) {
        return false;
    }
    key = token.substr(0, at);
    value = token.substr(at + 1);
    return true;
}

bool engine::decode_choice(const string& token,
                           const vector<string>& choices,
                           string& value) {
    for (const string& choice : choices) {
        if (token == choice) {
            value = choice;
            return true;
        }
    }
    return false;
}

int engine::id_compare(const string& left, const string& right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}
