#include "common.hpp"
using namespace std;
namespace engine {

bool Args::has(const string& key) const { return data.count(key) != 0; }
string Args::get(const string& key, const string& fallback) const {
    auto it = data.find(key);
    return it == data.end() ? fallback : it->second;
}

vector<string> lex_tokens(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool lex_is_int(const string& text) {
    if (text.empty() || text == "+" || text == "-") return false;
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) return false;
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

bool lex_to_i64(const string& text, i64& out) {
    if (!lex_is_int(text)) return false;
    try {
        size_t used = 0;
        out = stoll(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

bool lex_bounded(const string& text, i64 low, i64 high, i64& out) {
    return lex_to_i64(text, out) && out >= low && out <= high;
}

bool lex_is_id(const string& text) {
    if (text.empty() || text.size() > 16) return false;
    if (!isalpha(static_cast<unsigned char>(text[0])) || text[0] > 127) return false;
    for (char ch : text) {
        if (ch > 127 || (!isalnum(static_cast<unsigned char>(ch)) && ch != '_')) return false;
    }
    return text.find('_') == string::npos;
}

bool lex_only(const Args& args, const vector<string>& allowed) {
    for (const auto& entry : args.data) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) return false;
    }
    return true;
}

bool lex_parse_args(const vector<string>& tokens, Args& args) {
    for (const string& token : tokens) {
        if (count(token.begin(), token.end(), '=') != 1) return false;
        size_t pos = token.find('=');
        string key = token.substr(0, pos);
        string value = token.substr(pos + 1);
        if (key.empty() || value.empty() || args.data.count(key)) return false;
        if (key[0] < 'a' || key[0] > 'z') return false;
        for (char ch : key) {
            if (!(ch == '_' || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9'))) return false;
        }
        args.data[key] = value;
    }
    return true;
}

vector<string> lex_csv(const string& text) {
    vector<string> ids;
    size_t start = 0;
    while (start <= text.size()) {
        size_t comma = text.find(',', start);
        string part = text.substr(start, comma == string::npos ? string::npos : comma - start);
        if (!lex_is_id(part)) return {};
        if (find(ids.begin(), ids.end(), part) != ids.end()) return {};
        ids.push_back(part);
        if (comma == string::npos) break;
        start = comma + 1;
    }
    if (ids.size() > 8) return {};
    return ids;
}
}
