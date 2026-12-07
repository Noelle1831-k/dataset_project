#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const std::string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::split_kv(const vector<string> &tokens, unordered_map<string, string> &out) {
    out.clear();
    for (const auto &token : tokens) {
        size_t mark = token.find('=');
        if (mark == string::npos || mark == 0 || mark + 1 == token.size()) return false;
        if (token.find('=', mark + 1) != string::npos) return false;
        string key = token.substr(0, mark);
        if (out.count(key) != 0) return false;
        out[key] = token.substr(mark + 1);
    }
    return true;
}

bool engine::parse_int(const string &text, i64 &out) {
    if (text.empty()) return false;
    size_t start = 0;
    i64 sign = 1;
    if (text[0] == '-') { sign = -1; start = 1; }
    if (start == text.size()) return false;
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char c = text[i];
        if (c < '0' || c > '9') return false;
        i64 digit = static_cast<i64>(c - '0');
        if (value > (LLONG_MAX - digit) / 10) return false;
        value = value * 10 + digit;
    }
    out = sign * value;
    return true;
}

bool engine::bounded_int(const string &text, i64 low, i64 high, i64 &out) {
    i64 value = 0;
    if (!parse_int(text, value) || value < low || value > high) return false;
    out = value;
    return true;
}

bool engine::valid_atom(const string &text) {
    if (text.empty() || text.size() > 40) return false;
    for (char c : text) {
        bool ok = (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
                  (c >= 'a' && c <= 'z') || c == '_' || c == '-';
        if (!ok) return false;
    }
    return true;
}

string engine::trim(const string &text) {
    size_t left = 0;
    size_t right = text.size();
    while (left < right && isspace(static_cast<unsigned char>(text[left]))) ++left;
    while (right > left && isspace(static_cast<unsigned char>(text[right - 1]))) --right;
    return text.substr(left, right - left);
}

pair<string, vector<string>> engine::decode_command(const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) return {"", {}};
    string command = tokens[0];
    for (char &c : command) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    tokens.erase(tokens.begin());
    return {command, tokens};
}
