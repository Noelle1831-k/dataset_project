#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    return parts;
}

string engine::commandOf(const vector<string>& parts) {
    if (parts.empty()) return "";
    string command = parts[0];
    for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return command;
}

bool engine::expected(const vector<string>& parts, size_t count) {
    return parts.size() == count;
}

bool engine::parseI64(const string& token, i64 low, i64 high, i64& value) {
    if (token.empty()) return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) return false;
    i64 decoded = 0;
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) return false;
        decoded = decoded * 10 + (token[index] - '0');
        if (decoded > 100000000LL) return false;
    }
    if (start == 1) decoded = -decoded;
    if (decoded < low || decoded > high) return false;
    value = decoded;
    return true;
}

bool engine::parseWord(const string& token) {
    if (token.empty() || token.size() > 32) return false;
    for (char ch : token) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!isalnum(value) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::parseSkill(const string& token, string& skill) {
    string value = token;
    for (char& ch : value) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (const string& candidate : kSkills) {
        if (value == candidate) { skill = value; return true; }
    }
    return false;
}

bool engine::parseTrack(const string& token, string& track) {
    string value = token;
    for (char& ch : value) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (value == "CAREER" || value == "FRIENDS" || value == "FAMILY") {
        track = value;
        return true;
    }
    return false;
}
