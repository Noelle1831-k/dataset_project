#include "common.hpp"

#include <sstream>

using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string &line) {
    const size_t begin = line.find_first_not_of(" \t\r\n");
    if (begin == string::npos) {
        return {};
    }
    const size_t end = line.find_last_not_of(" \t\r\n");
    const string text = line.substr(begin, end - begin + 1);
    if (text[0] == '#') {
        return {};
    }
    vector<string> tokens;
    istringstream stream(text);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lex_decode_int(const string &token, i64 low, i64 high, i64 &out) {
    string body = token;
    bool negative = false;
    if (!body.empty() && (body[0] == '+' || body[0] == '-')) {
        negative = body[0] == '-';
        body.erase(body.begin());
    }
    if (body.empty()) {
        return false;
    }
    i64 value = 0;
    for (char ch : body) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        if (value > 100000000000000LL) {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::lex_decode_id(const string &token, string &out) {
    if (token.size() < 1 || token.size() > 12) {
        return false;
    }
    for (char ch : token) {
        const bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return false;
        }
    }
    out = token;
    return true;
}

bool engine::lex_decode_hex(const string &token, string &out) {
    string body = token;
    if (!body.empty() && body[0] == '#') {
        body.erase(body.begin());
    }
    if (body.size() != 6) {
        return false;
    }
    for (char ch : body) {
        if (!std::isxdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    for (char &ch : body) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    out = "#" + body;
    return true;
}

bool engine::lex_decode_role(const string &token, string &out) {
    string role = token;
    for (char &ch : role) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    for (const string &known : palette_roles()) {
        if (known == role) {
            out = role;
            return true;
        }
    }
    return false;
}

bool engine::lex_check_arity(const string &command, std::size_t count) {
    if (command == "DEFINE" || command == "FILTER") {
        return count == 3;
    }
    if (command == "UPDATE") {
        return count == 2 || count == 3;
    }
    if (command == "REMOVE" || command == "ROLLBACK" || command == "LEADERBOARD") {
        return count == 1;
    }
    return count == 0;
}
