#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::splitTokens(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::parseArgs(const vector<string> &tokens, size_t start, Args &args) {
    args.clear();
    for (size_t index = start; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos) {
            return false;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (key.empty() || value.empty()) {
            return false;
        }
        bool hasLower = false;
        for (char character : key) {
            if (character >= 'A' && character <= 'Z') {
                return false;
            }
            if (character >= 'a' && character <= 'z') {
                hasLower = true;
            }
        }
        if (!hasLower || args.find(key) != args.end()) {
            return false;
        }
        args[key] = value;
    }
    return true;
}

bool engine::parseInteger(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size() || text.size() - start > 9) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    value = static_cast<i64>(strtoll(text.c_str(), nullptr, 10));
    return true;
}

bool engine::exactKeys(const Args &args, initializer_list<const char *> required) {
    if (args.size() != required.size()) {
        return false;
    }
    for (const char *key : required) {
        if (args.find(key) == args.end()) {
            return false;
        }
    }
    return true;
}

bool engine::intKey(const Args &args, const char *key, i64 &value) {
    auto found = args.find(key);
    if (found == args.end()) {
        return false;
    }
    return parseInteger(found->second, value);
}

string engine::commandOf(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens[0];
    for (char &character : command) {
        character = static_cast<char>(toupper(character));
    }
    return command;
}
