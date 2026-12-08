#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && static_cast<unsigned char>(line[pos]) <= ' ') ++pos;
        if (pos >= line.size()) break;
        const size_t start = pos;
        while (pos < line.size() && static_cast<unsigned char>(line[pos]) > ' ') ++pos;
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

vector<string> engine::splitList(const string &text) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        const size_t at = text.find(',', start);
        parts.push_back(text.substr(start, at == string::npos ? string::npos : at - start));
        if (at == string::npos) break;
        start = at + 1;
    }
    return parts;
}

string engine::toLower(const string &text) {
    string out = text;
    for (char &ch : out) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return out;
}

bool engine::parseIntToken(const string &text, i64 &value, i64 low, i64 high) {
    if (text.empty()) return false;
    size_t pos = 0;
    const bool negative = text[0] == '-';
    if (negative) pos = 1;
    if (pos >= text.size()) return false;
    i64 parsed = 0;
    for (; pos < text.size(); ++pos) {
        const char ch = text[pos];
        if (ch < '0' || ch > '9') return false;
        parsed = parsed * 10 + (ch - '0');
        if (parsed > high) return false;
    }
    if (negative) parsed = -parsed;
    if (parsed < low || parsed > high) return false;
    value = parsed;
    return true;
}

string engine::parseIdent(const string &text, int maxLen) {
    if (text.empty() || static_cast<int>(text.size()) > maxLen) return "";
    for (const char ch : text) {
        const bool alnum = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') return "";
    }
    return text;
}

string engine::parseName(const string &text, int maxLen) {
    if (text.empty() || static_cast<int>(text.size()) > maxLen) return "";
    for (const char ch : text) {
        const bool alnum = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_') return "";
    }
    return text;
}

string engine::parseFormat(const string &text) {
    const string value = toLower(text);
    if (value == "csv" || value == "json" || value == "xml") return value;
    return "";
}

string engine::parseType(const string &text) {
    const string value = toLower(text);
    if (value == "int" || value == "str" || value == "bool") return value;
    return "";
}

bool engine::validString(const string &text) {
    if (text.empty() || text.size() > 32) return false;
    for (const char ch : text) {
        const bool alnum = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9');
        const bool punctuation = ch == '_' || ch == '.' || ch == ':' || ch == '/' || ch == '-';
        if (!alnum && !punctuation) return false;
    }
    return true;
}

string engine::parseBool(const string &text) {
    const string value = toLower(text);
    if (value == "true" || value == "1" || value == "yes") return "true";
    if (value == "false" || value == "0" || value == "no") return "false";
    return "";
}

i64 engine::truncDiv(i64 total, i64 count) {
    return count <= 0 ? 0 : total / count;
}
