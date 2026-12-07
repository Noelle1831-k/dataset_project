#include "common.hpp"
using namespace std;
using namespace engine;

// Strict ASCII name and unsigned bounded-integer decoding.
bool engine::valid_name(const string& text) {
    if (text.empty() || text.size() > 16) return false;
    const char first = text[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (size_t i = 1; i < text.size(); ++i) {
        const char ch = text[i];
        const bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_')) return false;
    }
    return true;
}

bool engine::parse_int(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) return false;
    const size_t first = text[0] == '+' ? 1 : 0;
    if (first == text.size()) return false;
    i64 value = 0;
    for (size_t i = first; i < text.size(); ++i) {
        const char ch = text[i];
        if (ch < '0' || ch > '9') return false;
        value = value * 10 + (ch - '0');
        if (value > high) return false;
    }
    if (value < low) return false;
    out = value;
    return true;
}

vector<string> engine::tokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::decode_pair(const string& token, string& key, string& value) {
    const size_t at = token.find('=');
    if (at == string::npos) return false;
    key = token.substr(0, at);
    value = token.substr(at + 1);
    return !key.empty() && !value.empty() && value.find('=') == string::npos;
}

Status engine::decode_fields(const vector<string>& tokens,
                             const vector<string>& allowed,
                             map<string, string>& fields) {
    for (const string& token : tokens) {
        string key;
        string value;
        if (!decode_pair(token, key, value)) return Status::BadArg;
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            return Status::BadField;
        }
        if (fields.count(key) != 0) return Status::BadArg;
        fields[key] = value;
    }
    return Status::Ok;
}
