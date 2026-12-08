#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::lex_tokenize(const string &line, vector<string> &tokens) {
    if (line.size() > 512) {
        return false;
    }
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
    return !tokens.empty() && tokens.size() <= 12;
}

bool engine::lex_split_pair(const string &token, string &key, string &value) {
    size_t at = token.find('=');
    if (at == string::npos) {
        return false;
    }
    key = token.substr(0, at);
    value = token.substr(at + 1);
    if (key.empty() || value.empty() || value.find('=') != string::npos) {
        return false;
    }
    key = lex_normalized(key);
    return true;
}

bool engine::lex_to_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start >= text.size()) {
        return false;
    }
    i64 number = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        number = number * 10 + (text[index] - '0');
    }
    if (text[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    out = number;
    return true;
}

bool engine::lex_unpack(const vector<string> &tokens, const vector<string> &allowed,
                        const vector<string> &required, Values &values) {
    if (tokens.size() > allowed.size()) {
        return false;
    }
    for (const string &token : tokens) {
        string key;
        string value;
        if (!lex_split_pair(token, key, value)) {
            return false;
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()
            || values.count(key) != 0) {
            return false;
        }
        values[key] = value;
    }
    for (const string &key : required) {
        if (values.count(key) == 0) {
            return false;
        }
    }
    return true;
}

string engine::lex_normalized(const string &text) {
    string folded = text;
    for (char &ch : folded) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return folded;
}

string engine::lex_command(const vector<string> &commands, const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command;
    for (char ch : tokens[0]) {
        command.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return find(commands.begin(), commands.end(), command) == commands.end() ? "" : command;
}
