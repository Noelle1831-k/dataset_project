#include "common.hpp"
using namespace std;
namespace engine {
vector<string> tokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool valid_id(const string& token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_bound(const string& token, i64 low, i64 high, i64& out) {
    if (token.empty()) {
        return false;
    }
    size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size()) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    try {
        i64 value = stoll(token);
        if (value < low || value > high) {
            return false;
        }
        out = value;
        return true;
    } catch (const exception&) {
        return false;
    }
}

string canonical_command(const vector<string>& tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (char& ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return command;
}
}
