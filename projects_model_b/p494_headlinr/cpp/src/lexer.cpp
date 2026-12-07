#include "common.hpp"
using namespace std;
using namespace engine;

string engine::trim_copy(const string& text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) ++first;
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) --last;
    return text.substr(first, last - first);
}

vector<string> engine::split_ws(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

string engine::upper_copy(const string& text) {
    string result = text;
    for (char& value : result) value = static_cast<char>(toupper(static_cast<unsigned char>(value)));
    return result;
}

bool engine::is_slug(const string& value) {
    if (value.empty() || value.size() > 24) return false;
    if (!islower(static_cast<unsigned char>(value[0])) && !isdigit(static_cast<unsigned char>(value[0]))) return false;
    for (char ch : value) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch))
            && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::parse_i64(const string& value, i64 low, i64 high, i64& output) {
    if (value.empty()) return false;
    i64 number = 0;
    for (char ch : value) {
        if (!isdigit(static_cast<unsigned char>(ch))) return false;
        number = number * 10 + (ch - '0');
        if (number > high) return false;
    }
    if (number < low) return false;
    output = number;
    return true;
}

Parsed engine::parse_line(const string& line) {
    Parsed parsed;
    vector<string> tokens = split_ws(line);
    if (tokens.empty()) {
        parsed.status = Status::Empty;
        return parsed;
    }
    parsed.command = upper_copy(tokens[0]);
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()
            || token.find('=', at + 1) != string::npos) {
            parsed.status = Status::BadArg;
            return parsed;
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (parsed.fields.count(key) != 0) {
            parsed.status = Status::BadArg;
            return parsed;
        }
        parsed.fields[key] = value;
    }
    return parsed;
}
