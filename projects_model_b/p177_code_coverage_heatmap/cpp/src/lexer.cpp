#include "../src/common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
        if (tokens.size() > 9) {
            break;
        }
    }
    return tokens;
}

bool engine::valid_identifier(const string &text) {
    if (text.empty() || text.size() > MAX_ID_LEN) {
        return false;
    }
    for (char character : text) {
        unsigned char value = static_cast<unsigned char>(character);
        if (value != '_' && value != '-' && !isalnum(value)) {
            return false;
        }
    }
    return true;
}

bool engine::valid_path(const string &text) {
    if (text.empty() || text.size() > MAX_PATH_LEN) {
        return false;
    }
    for (char character : text) {
        unsigned char value = static_cast<unsigned char>(character);
        if (value != '.' && value != '_' && value != '/' && value != '-' && !isalnum(value)) {
            return false;
        }
    }
    return true;
}

optional<i64> engine::parse_uint(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        return nullopt;
    }
    i64 value = 0;
    for (char character : text) {
        if (character < '0' || character > '9') {
            return nullopt;
        }
        value = value * 10 + (character - '0');
        if (value > high) {
            return nullopt;
        }
    }
    if (value < low) {
        return nullopt;
    }
    return value;
}

string engine::command_of(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string command = tokens.front();
    for (char &character : command) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    return command;
}
