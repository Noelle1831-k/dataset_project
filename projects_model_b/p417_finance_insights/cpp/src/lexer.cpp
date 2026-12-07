#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::tokenize(const string& line, string& command, vector<string>& args) {
    args.clear();
    size_t pos = 0;
    vector<string> parts;
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) ++pos;
        size_t start = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) ++pos;
        if (pos > start) parts.push_back(line.substr(start, pos - start));
    }
    if (parts.empty()) return false;
    command = parts[0];
    for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    args.assign(parts.begin() + 1, parts.end());
    return true;
}

bool engine::parse_integer(const string& text, i64 low, i64 high, i64& value) {
    if (text.empty() || text[0] == '+' || text[0] == '-') return false;
    for (char ch : text) if (!isdigit(static_cast<unsigned char>(ch))) return false;
    try {
        i64 parsed = stoll(text);
        if (parsed < low || parsed > high) return false;
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

bool engine::valid_ident(const string& text, size_t limit) {
    if (text.empty() || text.size() > limit) return false;
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::valid_label(const string& text, size_t limit) { return valid_ident(text, limit); }

string engine::normalize_kind(const string& text) {
    string kind = text;
    for (char& ch : kind) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return kind == "income" || kind == "expense" ? kind : "";
}

bool engine::command_arity(const string& command, size_t count) {
    if (command == "REPORT") return count == 1 || count == 2;
    if (command == "ACCOUNT") return count == 2;
    if (command == "RECORD") return count == 5;
    if (command == "UPDATE") return count == 3;
    if (command == "REMOVE") return count == 1;
    if (command == "FILTER") return count == 4;
    if (command == "ROLLBACK") return count == 1;
    return false;
}
