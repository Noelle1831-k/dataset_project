#include "common.hpp"
using namespace std;
using namespace engine;

static bool idChar(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
}

bool engine::validId(const string& value) {
    if (value.empty() || value.size() > 32) return false;
    for (char ch : value) if (!idChar(ch)) return false;
    return true;
}

bool engine::validVault(const string& value) {
    if (value.empty() || value.size() > 24) return false;
    for (char ch : value) if (!idChar(ch)) return false;
    return true;
}

bool engine::validService(const string& value) {
    if (value.empty() || value.size() > 48) return false;
    for (char ch : value) {
        if (ch < 33 || ch > 126 || ch == '=') return false;
    }
    return true;
}

bool engine::validSecret(const string& value) {
    if (value.empty() || value.size() > 64) return false;
    for (char ch : value) if (ch < 33 || ch > 126) return false;
    return true;
}

bool engine::parseBounded(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) return false;
    size_t pos = text[0] == '-' ? 1 : 0;
    if (pos == text.size()) return false;
    for (size_t i = pos; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) return false;
    }
    if (text.size() - pos > 12) return false;
    i64 value = 0;
    for (size_t i = pos; i < text.size(); ++i) value = value * 10 + (text[i] - '0');
    if (pos == 1) value = -value;
    if (value < low || value > high) return false;
    out = value;
    return true;
}

ParseResult engine::parseLine(const string& line) {
    ParseResult result;
    istringstream stream(line);
    string word;
    if (!(stream >> result.command)) return result;
    if (result.command.empty()) return result;
    for (char& ch : result.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (!all_of(result.command.begin(), result.command.end(),
                [](char ch) { return isalpha(static_cast<unsigned char>(ch)); })) return result;
    while (stream >> word) {
        size_t split = word.find('=');
        if (split == string::npos) return result;
        string key = word.substr(0, split);
        string value = word.substr(split + 1);
        if (key.empty() || value.empty()) return result;
        for (char ch : key) {
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') return result;
        }
        if (result.args.count(key)) return result;
        result.args[key] = value;
    }
    result.ok = true;
    return result;
}
