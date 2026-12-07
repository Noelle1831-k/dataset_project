#include "common.hpp"
#include <cctype>
#include <sstream>

using namespace std;
namespace engine {

vector<string> lex_tokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string lex_upper(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool lex_is_id(const string& text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

const char* lex_signed(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) {
        return "VALUE";
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '-') {
        negative = true;
        index += 1;
    }
    if (index >= text.size()) {
        return "VALUE";
    }
    i64 value = 0;
    for (; index < text.size(); index += 1) {
        const char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return "VALUE";
        }
        if (value > 1000000000LL) {
            return "RANGE";
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    out = value;
    return nullptr;
}

const char* lex_unsigned(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) {
        return "RANGE";
    }
    i64 value = 0;
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return "RANGE";
        }
        if (value > 1000000000LL) {
            return "RANGE";
        }
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    out = value;
    return nullptr;
}

const char* lex_columns(const string& text, int ncols, vector<i64>& out) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        const size_t comma = text.find(',', start);
        if (comma == string::npos) {
            parts.push_back(text.substr(start));
            break;
        }
        parts.push_back(text.substr(start, comma - start));
        start = comma + 1;
    }
    if (static_cast<int>(parts.size()) != ncols) {
        return "SHAPE";
    }
    out.clear();
    for (const string& part : parts) {
        i64 value = 0;
        const char* code = lex_signed(part, kMinCell, kMaxCell, value);
        if (code != nullptr) {
            return code;
        }
        out.push_back(value);
    }
    return nullptr;
}

}
