#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::COMMANDS = {
    "HIRE", "ASSIGN", "FEEDBACK", "TRAIN", "ROLLBACK", "FILTER", "REPORT"};
const vector<string> engine::EXITS = {"EXIT", "QUIT"};

vector<string> engine::lex_split(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string engine::lex_command(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (char &letter : command) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return command;
}

bool engine::lex_parse_int(const string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size() || token.size() - start > 9) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    i64 parsed = 0;
    for (size_t index = start; index < token.size(); ++index) {
        parsed = parsed * 10 + (token[index] - '0');
    }
    if (start == 1 && token[0] == '-') {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool engine::lex_valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    if (!(token[0] >= 'a' && token[0] <= 'z')) {
        return false;
    }
    for (char letter : token) {
        bool lower = letter >= 'a' && letter <= 'z';
        bool digit = letter >= '0' && letter <= '9';
        if (!lower && !digit && letter != '_') {
            return false;
        }
    }
    return true;
}

bool engine::lex_parse_kv(const vector<string> &tokens,
                          const vector<string> &allowed,
                          map<string, string> &values) {
    values.clear();
    for (const string &token : tokens) {
        size_t equal = token.find('=');
        if (equal == string::npos || token.find('=', equal + 1) != string::npos) {
            return false;
        }
        string key = token.substr(0, equal);
        string value = token.substr(equal + 1);
        if (find(allowed.begin(), allowed.end(), key) == allowed.end() ||
            values.count(key) != 0 || value.empty()) {
            return false;
        }
        values[key] = value;
    }
    return true;
}
