#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool all_lower(const string& text) {
    for (char ch : text) {
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_') continue;
        return false;
    }
    return true;
}
}  // namespace

bool engine::lex_split_line(const string& line, vector<string>& tokens) {
    tokens.clear();
    istringstream stream(line);
    string token;
    while (stream >> token) {
        if (token.size() > static_cast<size_t>(MAX_TOKEN)) return false;
        tokens.push_back(token);
        if (static_cast<int>(tokens.size()) > MAX_PARTS) return false;
    }
    return true;
}

bool engine::lex_decode_pairs(const vector<string>& tokens, Pairs& pairs) {
    pairs.clear();
    set<string> seen;
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string& token = tokens[i];
        const size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) return false;
        const string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        if (!lex_valid_ident(key, 16) || !all_lower(key)) return false;
        if (seen.count(key) != 0) return false;
        seen.insert(key);
        pairs.push_back(Pair{key, value});
    }
    return true;
}

bool engine::lex_parse_int(const string& text, i64& value) {
    if (text.empty()) return false;
    for (char ch : text) {
        if (ch < '0' || ch > '9') return false;
    }
    try {
        std::size_t used = 0;
        value = std::stoll(text, &used, 10);
        return used == text.size();
    } catch (const std::exception&) {
        return false;
    }
}

bool engine::lex_valid_ident(const string& text, std::size_t maximum) {
    if (text.empty() || text.size() > maximum) return false;
    for (char ch : text) {
        const unsigned char byte = static_cast<unsigned char>(ch);
        if (std::isalnum(byte) == 0 && ch != '-' && ch != '_') return false;
    }
    return true;
}

bool engine::lex_in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

const string* engine::lex_value(const Pairs& pairs, const string& key) {
    for (const Pair& pair : pairs) {
        if (pair.key == key) return &pair.value;
    }
    return nullptr;
}

bool engine::lex_missing(const Pairs& pairs, const string& key) {
    const string* value = lex_value(pairs, key);
    return value == nullptr || value->empty();
}
