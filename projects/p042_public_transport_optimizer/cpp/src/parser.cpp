#include "app.hpp"

#include <cctype>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool is_comment(const vector<string> &tokens) {
    if (tokens.empty()) {
        return false;
    }
    return tokens[0].size() > 0 && tokens[0][0] == '#';
}

bool parse_integer(const string &token, int &value) {
    if (token.empty() || token.size() > 9) {
        return false;
    }
    int result = 0;
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
    }
    value = result;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > static_cast<size_t>(ID_MAX)) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool inside = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!inside) {
            return false;
        }
    }
    return true;
}

string upper_copy(const string &text) {
    string result = text;
    for (size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}
