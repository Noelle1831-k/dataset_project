#include "common.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>
using namespace std;
using namespace engine;

namespace engine {

vector<string> lexTokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string lexUpper(const string &token) {
    string result = token;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

string lexLower(const string &token) {
    string result = token;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool lexValidIdent(const string &token) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    if (token.front() < 'a' || token.front() > 'z') {
        return false;
    }
    for (char ch : token) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool lexInteger(const string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = (token.front() == '+' || token.front() == '-') ? 1 : 0;
    bool negative = token.front() == '-';
    if (start >= token.size()) {
        return false;
    }
    i64 parsed = 0;
    for (size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        i64 digit = ch - '0';
        if (parsed > (numeric_limits<i64>::max() - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    value = negative ? -parsed : parsed;
    return value >= low && value <= high;
}

const vector<string> &lexCommands() {
    static const vector<string> commands = {
        "FOUND", "BUILD", "ADVANCE", "DEMOLISH", "STATUS", "RANK", "UNDO", "EXIT", "QUIT"};
    return commands;
}

} // namespace engine
