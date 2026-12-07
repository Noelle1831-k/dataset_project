#include "common.hpp"

using namespace std;
using namespace engine;

void engine::tokenize_line(const string& line, vector<string>& tokens) {
    tokens.clear();
    istringstream stream(line);
    string part;
    while (stream >> part) {
        tokens.push_back(part);
    }
}

bool engine::decode_args(const vector<string>& tokens, Args& args) {
    args.clear();
    for (const string& token : tokens) {
        const size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) {
            return false;
        }
        const string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        if (args.count(key) != 0) {
            return false;
        }
        args[key] = value;
    }
    return true;
}

bool engine::parse_int(const string& text, int low, int high, int& value) {
    if (text.empty()) {
        return false;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    i64 magnitude = 0;
    for (size_t i = start; i < text.size(); ++i) {
        magnitude = magnitude * 10 + (text[i] - '0');
        if (magnitude > 1000000000LL) {
            return false;
        }
    }
    const i64 signed_value = (text[0] == '-') ? -magnitude : magnitude;
    if (signed_value < low || signed_value > high) {
        return false;
    }
    value = static_cast<int>(signed_value);
    return true;
}

bool engine::parse_decimal10(const string& text, int low, int high, i64& value) {
    if (text.empty()) {
        return false;
    }
    bool negative = false;
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    size_t dot = text.find('.', start);
    if (dot != string::npos && text.find('.', dot + 1) != string::npos) {
        return false;
    }
    const size_t whole_end = (dot == string::npos) ? text.size() : dot;
    if (whole_end <= start) {
        return false;
    }
    i64 whole = 0;
    for (size_t i = start; i < whole_end; ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
        whole = whole * 10 + (text[i] - '0');
        if (whole > 100000000LL) {
            return false;
        }
    }
    int fraction = 0;
    if (dot != string::npos) {
        if (dot + 1 >= text.size() || dot + 2 < text.size()) {
            return false;
        }
        if (!isdigit(static_cast<unsigned char>(text[dot + 1]))) {
            return false;
        }
        fraction = text[dot + 1] - '0';
    }
    i64 tenths = whole * 10 + fraction;
    if (negative) {
        tenths = -tenths;
    }
    if (tenths < low || tenths > high) {
        return false;
    }
    value = tenths;
    return true;
}

bool engine::valid_id(const string& text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!(islower(static_cast<unsigned char>(ch)) ||
              isdigit(static_cast<unsigned char>(ch)) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool engine::valid_name(const string& text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool engine::exact_keys(const Args& args, const vector<string>& required,
                        const vector<string>& optional) {
    for (const string& key : required) {
        if (args.count(key) == 0) {
            return false;
        }
    }
    for (const auto& item : args) {
        if (find(required.begin(), required.end(), item.first) != required.end()) {
            continue;
        }
        if (find(optional.begin(), optional.end(), item.first) != optional.end()) {
            continue;
        }
        return false;
    }
    return true;
}
