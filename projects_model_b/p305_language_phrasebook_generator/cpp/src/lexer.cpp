#include "common.hpp"
using namespace std;
using namespace engine;

optional<int> engine::parse_int(const string& text) {
    if (text.empty()) return nullopt;
    size_t start = text[0] == '-' ? 1 : 0;
    size_t digits = text.size() - start;
    if (digits < 1 || digits > 9) return nullopt;
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return nullopt;
    }
    return static_cast<int>(stoll(text));
}

bool engine::is_word(const string& text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) return false;
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

bool engine::Fields::has(const string& key) const {
    return values.find(key) != values.end();
}

Decoded engine::decode_line(const string& raw) {
    Decoded result;
    size_t pos = 0;
    vector<string> tokens;
    while (pos < raw.size()) {
        while (pos < raw.size() && isspace(static_cast<unsigned char>(raw[pos]))) ++pos;
        if (pos >= raw.size()) break;
        size_t end = pos;
        while (end < raw.size() && !isspace(static_cast<unsigned char>(raw[end]))) ++end;
        tokens.push_back(raw.substr(pos, end - pos));
        pos = end;
    }
    if (tokens.empty()) {
        result.blank = true;
        return result;
    }
    result.command = tokens[0];
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string& token = tokens[i];
        size_t first = token.find('=');
        if (first == string::npos || first != token.rfind('=')) {
            result.error = "SYNTAX";
            return result;
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        if (key.empty() || value.empty() || result.fields.has(key)) {
            result.error = "ARG";
            return result;
        }
        result.fields.values[key] = value;
    }
    return result;
}

string engine::require_fields(const Fields& fields,
                              initializer_list<const char*> allowed,
                              initializer_list<const char*> required) {
    for (const auto& entry : fields.values) {
        bool found = false;
        for (const char* key : allowed) {
            if (entry.first == key) found = true;
        }
        if (!found) return "ARG";
    }
    for (const char* key : required) {
        if (!fields.has(key)) return "ARG";
    }
    return "";
}
