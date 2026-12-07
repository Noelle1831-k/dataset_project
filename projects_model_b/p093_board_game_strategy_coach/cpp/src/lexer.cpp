#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::lex_parse(const vector<string> &tokens, Fields &fields) {
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) return false;
        string key = token.substr(0, split);
        if (fields.find(key) != fields.end()) return false;
        fields[key] = token.substr(split + 1);
    }
    return true;
}

bool engine::lex_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) return false;
    size_t index = 0;
    if (text[0] == '-') index = 1;
    if (index >= text.size()) return false;
    for (size_t cursor = index; cursor < text.size(); ++cursor) {
        if (!isdigit(static_cast<unsigned char>(text[cursor]))) return false;
    }
    errno = 0;
    char *end = nullptr;
    const long long value = strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0') return false;
    if (value < low || value > high) return false;
    out = static_cast<i64>(value);
    return true;
}

bool engine::lex_id(const string &text) {
    if (text.empty() || text.size() > 12) return false;
    if (!isalpha(static_cast<unsigned char>(text[0]))) return false;
    for (char ch : text) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalnum(byte) && ch != '_') return false;
    }
    return true;
}

bool engine::lex_keys(const Fields &fields, const vector<string> &required,
                      const vector<string> &optional) {
    for (const string &key : required) {
        if (fields.find(key) == fields.end()) return false;
    }
    for (const auto &pair : fields) {
        if (find(required.begin(), required.end(), pair.first) != required.end()) continue;
        if (find(optional.begin(), optional.end(), pair.first) == optional.end()) return false;
    }
    return true;
}
