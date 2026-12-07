#include "common.hpp"
using namespace std;
using namespace engine;

static bool all_digits(const string& text) {
    if (text.empty()) return false;
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

string engine::to_upper(string text) {
    for (char& ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

ParsedLine engine::parse_line(const string& line) {
    istringstream stream(line);
    vector<string> parts;
    string part;
    while (stream >> part) parts.push_back(part);
    if (parts.empty()) throw EngineError{"EMPTY"};
    static const vector<string> commands = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
    ParsedLine parsed;
    parsed.cmd = to_upper(parts[0]);
    if (find(commands.begin(), commands.end(), parsed.cmd) == commands.end()) throw EngineError{"CMD"};
    for (size_t index = 1; index < parts.size(); ++index) {
        const string& fragment = parts[index];
        size_t eq = fragment.find('=');
        if (eq == string::npos || eq == 0) throw EngineError{"SYNTAX"};
        string key = fragment.substr(0, eq);
        string value = fragment.substr(eq + 1);
        if (value.empty() || key.empty()) throw EngineError{"SYNTAX"};
        if (!islower(static_cast<unsigned char>(key[0]))) throw EngineError{"SYNTAX"};
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_')
                throw EngineError{"SYNTAX"};
        }
        if (parsed.fields.count(key) != 0) throw EngineError{"SYNTAX"};
        parsed.fields[key] = value;
    }
    return parsed;
}

i64 engine::parse_uint(const string& text, i64 low, i64 high) {
    if (!all_digits(text) || (text.size() > 1 && text[0] == '0')) throw EngineError{"TYPE"};
    i64 value = 0;
    try { value = stoll(text); } catch (...) { throw EngineError{"TYPE"}; }
    if (value < low || value > high) throw EngineError{"RANGE"};
    return value;
}

i64 engine::parse_signed(const string& text, i64 low, i64 high) {
    if (text.size() < 2 || (text[0] != '+' && text[0] != '-') || !all_digits(text.substr(1)))
        throw EngineError{"TYPE"};
    if (text.size() > 2 && text[1] == '0') throw EngineError{"TYPE"};
    i64 value = 0;
    try { value = stoll(text); } catch (...) { throw EngineError{"TYPE"}; }
    if (value < low || value > high) throw EngineError{"RANGE"};
    return value;
}

string engine::parse_id(const string& text) {
    if (text.empty() || text.size() > 12 || !isalpha(static_cast<unsigned char>(text[0])))
        throw EngineError{"TYPE"};
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') throw EngineError{"TYPE"};
    }
    return text;
}

string engine::parse_zone(const string& text) {
    if (text.empty() || text.size() > 12 || !islower(static_cast<unsigned char>(text[0]))
        || !isalpha(static_cast<unsigned char>(text[0]))) throw EngineError{"TYPE"};
    for (char ch : text) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-')
            throw EngineError{"TYPE"};
    }
    return text;
}

string engine::parse_choice(const string& text, const vector<string>& choices) {
    string upper = to_upper(text);
    if (find(choices.begin(), choices.end(), upper) == choices.end()) throw EngineError{"ARG"};
    return upper;
}
