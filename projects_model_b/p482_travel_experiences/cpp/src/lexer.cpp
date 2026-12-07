#include "common.hpp"

#include <cctype>

namespace engine {

using namespace std;

const char *ID_ALPHABET = "abcdefghijklmnopqrstuvwxyz0123456789_-";
const char *WORD_ALPHABET = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

bool FieldMap::has(const string &key) const {
    for (const auto &entry : entries) {
        if (entry.first == key) {
            return true;
        }
    }
    return false;
}

string FieldMap::get(const string &key) const {
    for (const auto &entry : entries) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    throw Fault("BAD_FIELD");
}

size_t FieldMap::size() const {
    return entries.size();
}

ParsedLine tokenize(const string &line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        throw Fault("SYNTAX");
    }
    if (parts.size() > 25) {
        throw Fault("SYNTAX");
    }
    string command = parts[0];
    if (command.size() > 16) {
        throw Fault("UNKNOWN_CMD");
    }
    for (char ch : command) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            throw Fault("UNKNOWN_CMD");
        }
    }
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    vector<pair<string, string>> fields;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        size_t equal = part.find('=');
        if (equal == string::npos || part.find('=', equal + 1) != string::npos) {
            throw Fault("SYNTAX");
        }
        string key = part.substr(0, equal);
        string value = part.substr(equal + 1);
        if (key.empty() || value.empty() || key.size() > 24 || value.size() > 64) {
            throw Fault("SYNTAX");
        }
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        fields.emplace_back(key, value);
    }
    return ParsedLine{command, fields};
}

FieldMap field_map(const vector<pair<string, string>> &fields) {
    FieldMap map;
    for (const auto &field : fields) {
        if (map.has(field.first)) {
            throw Fault("DUP_KEY");
        }
        map.entries.push_back(field);
    }
    return map;
}

i64 parse_int(const string &text) {
    size_t start = 0;
    bool negative = false;
    if (!text.empty() && (text[0] == '-' || text[0] == '+')) {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        throw Fault("TYPE");
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw Fault("TYPE");
        }
    }
    if (text.size() - start > 12) {
        throw Fault("RANGE");
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        value = value * 10 + (text[index] - '0');
    }
    return negative ? -value : value;
}

i64 parse_range(const string &text, i64 low, i64 high) {
    i64 value = parse_int(text);
    if (value < low || value > high) {
        throw Fault("RANGE");
    }
    return value;
}

string parse_word(const string &text, size_t low, size_t high, const string &alphabet, const string &code) {
    if (text.empty() || text.size() < low || text.size() > high) {
        throw Fault(code);
    }
    for (char ch : text) {
        if (alphabet.find(ch) == string::npos) {
            throw Fault(code);
        }
    }
    return text;
}

string parse_choice(const string &text, const vector<string> &choices, const string &code) {
    string lowered = text;
    for (char &ch : lowered) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (find(choices.begin(), choices.end(), lowered) == choices.end()) {
        throw Fault(code);
    }
    return lowered;
}

}  // namespace engine
