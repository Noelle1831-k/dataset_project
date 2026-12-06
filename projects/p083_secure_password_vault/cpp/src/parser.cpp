#include "app.hpp"

static bool alnumChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= '0' && ch <= '9';
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseUint(const string &token, int low, int high, int &out) {
    if (token.empty() || static_cast<int>(token.size()) > MAX_ID_DIGITS) {
        return false;
    }
    int value = 0;
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
    }
    if (value < low) {
        return false;
    }
    out = value;
    return true;
}

bool validVaultName(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > VAULT_NAME_MAX) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (!alnumChar(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validSite(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > SITE_MAX) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (alnumChar(ch)) {
            continue;
        }
        if (ch != '.' && ch != '-' && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validSearch(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > SEARCH_MAX) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        unsigned char code = static_cast<unsigned char>(token[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool validPassword(const string &token) {
    int size = static_cast<int>(token.size());
    if (size < PASSWORD_MIN || size > PASSWORD_MAX) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        unsigned char code = static_cast<unsigned char>(token[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

int charClass(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 0;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 2;
    }
    return 3;
}

bool modeClasses(const string &mode, vector<int> &out) {
    if (mode.empty() || static_cast<int>(mode.size()) > 4) {
        return false;
    }
    out.clear();
    for (size_t index = 0; index < mode.size(); index += 1) {
        char ch = mode[index];
        int cid = -1;
        if (ch == 'L') {
            cid = 0;
        } else if (ch == 'U') {
            cid = 1;
        } else if (ch == 'D') {
            cid = 2;
        } else if (ch == 'S') {
            cid = 3;
        } else {
            return false;
        }
        if (find(out.begin(), out.end(), cid) == out.end()) {
            out.push_back(cid);
        }
    }
    return true;
}
