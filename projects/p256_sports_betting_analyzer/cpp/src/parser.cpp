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

bool parseIntToken(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (parsed > 900000000000000LL) {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        index += 1;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool positiveInt(const string &token, long long &value) {
    return parseIntToken(token, value) && value > 0;
}

bool nonnegativeInt(const string &token, long long &value) {
    return parseIntToken(token, value) && value >= 0;
}

bool validId(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (char ch : token) {
        bool okay = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool validTeam(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (char ch : token) {
        bool okay = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' || ch == '.';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool parseOutcome(const string &token, char &value) {
    if (token.size() != 1) {
        return false;
    }
    char ch = token[0];
    if (ch >= 'a' && ch <= 'z') {
        ch = static_cast<char>(ch - 'a' + 'A');
    }
    if (ch != 'H' && ch != 'D' && ch != 'A') {
        return false;
    }
    value = ch;
    return true;
}

bool parseOdds(const string &token, int &value) {
    long long parsed = 0;
    if (!parseIntToken(token, parsed) || parsed < 101 || parsed > 100000) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseForm(const string &token, int &value) {
    long long parsed = 0;
    if (!parseIntToken(token, parsed) || parsed < 0 || parsed > 100) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}
