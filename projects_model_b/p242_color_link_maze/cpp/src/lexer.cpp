#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::lexInt(const string &token, i64 lo, i64 hi, i64 &out) {
    if (token.empty() || token.size() > 11) return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size() || token.size() - start > 10) return false;
    for (size_t i = start; i < token.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(token[i]))) return false;
    }
    i64 value = 0;
    istringstream parser(token);
    if (!(parser >> value)) return false;
    if (value < lo || value > hi) return false;
    out = value;
    return true;
}

bool engine::lexPos(const string &token, int &out) {
    i64 value = 0;
    if (!lexInt(token, 0, MAX_DIM - 1, value)) return false;
    out = static_cast<int>(value);
    return true;
}

bool engine::lexId(const string &token, int &out) {
    i64 value = 0;
    if (!lexInt(token, 1, MAX_ID, value)) return false;
    out = static_cast<int>(value);
    return true;
}

string engine::commandOf(const vector<string> &tokens) {
    if (tokens.empty()) return "";
    string command = tokens[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return command;
}
