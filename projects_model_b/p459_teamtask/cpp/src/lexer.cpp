#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

vector<string> engine::lexTokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lexInteger(const string &token, i64 &value) {
    if (token.empty()) return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) return false;
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) return false;
    }
    value = stoll(token);
    return true;
}

bool engine::lexBounded(const string &token, i64 low, i64 high, i64 &value, string &error) {
    if (!lexInteger(token, value)) {
        error = "SYNTAX";
        return false;
    }
    if (value < low || value > high) {
        error = "RANGE";
        return false;
    }
    return true;
}

bool engine::lexIdentifier(const string &token) {
    if (token.empty() || token.size() > 32) return false;
    for (char character : token) {
        if (!(isalnum(static_cast<unsigned char>(character)) || character == '_' || character == '-')) {
            return false;
        }
    }
    return true;
}

bool engine::lexAssignment(const string &token, string &key, string &value) {
    size_t marker = token.find('=');
    if (marker == string::npos || marker == 0 || marker + 1 == token.size()) return false;
    key = token.substr(0, marker);
    value = token.substr(marker + 1);
    return true;
}
