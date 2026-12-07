#include "app.hpp"

using namespace std;

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInts(const vector<string> &tokens, int count, vector<int> &out) {
    if (static_cast<int>(tokens.size()) != count + 1) {
        return false;
    }
    out.clear();
    for (int i = 1; i < static_cast<int>(tokens.size()); i += 1) {
        istringstream stream(tokens[i]);
        long long value = 0;
        char extra = 0;
        if (!(stream >> value)) {
            return false;
        }
        if (stream >> extra) {
            return false;
        }
        out.push_back(static_cast<int>(value));
    }
    return true;
}

string tokenError(const vector<string> &tokens, int count) {
    if (static_cast<int>(tokens.size()) != count + 1) {
        return "ERR ARGS";
    }
    vector<int> values;
    if (!parseInts(tokens, count, values)) {
        return "ERR NOT_INT";
    }
    return "";
}

bool validInit(int rows, int cols, int moves, int level, int seed) {
    if (rows < 3 || rows > 12) {
        return false;
    }
    if (cols < 3 || cols > 12) {
        return false;
    }
    if (moves < 1 || moves > 999) {
        return false;
    }
    if (level < 1 || level > 9) {
        return false;
    }
    return seed >= 0 && seed <= 99999;
}

bool validRank(int k) {
    return k >= 1 && k <= 100;
}
