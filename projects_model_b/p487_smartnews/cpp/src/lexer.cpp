#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool wordChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool keyChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

vector<string> splitTokens(const string& raw) {
    vector<string> tokens;
    size_t index = 0;
    while (index < raw.size()) {
        while (index < raw.size() && std::isspace(static_cast<unsigned char>(raw[index]))) {
            ++index;
        }
        size_t start = index;
        while (index < raw.size() && !std::isspace(static_cast<unsigned char>(raw[index]))) {
            ++index;
        }
        if (index > start) tokens.push_back(raw.substr(start, index - start));
    }
    return tokens;
}

}

namespace engine {
namespace lex {

Status parseLine(const string& raw, Line& line, bool& empty) {
    empty = false;
    line = Line{};
    if (raw.size() > 8192) return Status::Syntax;
    vector<string> tokens = splitTokens(raw);
    if (tokens.empty()) {
        empty = true;
        return Status::Ok;
    }
    if (tokens.size() - 1 > 12) return Status::Syntax;
    line.command = tokens[0];
    for (char& ch : line.command) {
        if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
        if (!(ch >= 'A' && ch <= 'Z')) return Status::Syntax;
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals != token.rfind('=')) {
            return Status::Syntax;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (value.empty() || key.size() > 20) return Status::Syntax;
        for (char& ch : key) {
            if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'a' + 'A');
            if (!keyChar(ch)) return Status::Syntax;
        }
        if (line.fields.count(key) != 0U) return Status::Syntax;
        line.fields[key] = value;
    }
    return Status::Ok;
}

Status checkKeys(const Line& line, initializer_list<const char*> allowed,
                 initializer_list<const char*> required) {
    for (const auto& entry : line.fields) {
        bool found = false;
        for (const char* key : allowed) {
            if (entry.first == key) {
                found = true;
                break;
            }
        }
        if (!found) return Status::BadArg;
    }
    for (const char* key : required) {
        if (line.fields.count(key) == 0U) return Status::BadArg;
    }
    return Status::Ok;
}

Status readInt(const Line& line, const string& key, i64& value,
               i64 minimum, i64 maximum, bool required, i64 fallback) {
    auto found = line.fields.find(key);
    if (found == line.fields.end()) {
        if (!required) {
            value = fallback;
            return Status::Ok;
        }
        return Status::BadArg;
    }
    const string& text = found->second;
    bool negative = !text.empty() && text[0] == '-';
    size_t start = negative ? 1U : 0U;
    if (start == text.size() || text.size() - start > 9U) return Status::BadArg;
    i64 parsed = 0;
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') return Status::BadArg;
        parsed = parsed * 10 + (ch - '0');
    }
    if (negative) parsed = -parsed;
    if (parsed < minimum || parsed > maximum) return Status::Range;
    value = parsed;
    return Status::Ok;
}

Status readWord(const Line& line, const string& key, string& value,
                size_t maximum, bool required) {
    auto found = line.fields.find(key);
    if (found == line.fields.end()) return required ? Status::BadArg : Status::Ok;
    const string& text = found->second;
    if (text.empty() || text.size() > maximum) return Status::BadArg;
    for (char ch : text) {
        if (!wordChar(ch)) return Status::BadArg;
    }
    value = text;
    return Status::Ok;
}

}
}
