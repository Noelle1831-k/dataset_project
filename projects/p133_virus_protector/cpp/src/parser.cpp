#include "app.hpp"

#include <cctype>
#include <sstream>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool isValidId(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool isValidName(const string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-' || ch == '.' || ch == '/')) {
            return false;
        }
    }
    return true;
}

bool parseIntStrict(const string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '-' || text[0] == '+') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long parsed = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000000000LL) {
            return false;
        }
    }
    if (text[0] == '-') {
        parsed = -parsed;
    }
    value = parsed;
    return true;
}

bool parseSeverity(const string &text, int &value) {
    long long parsed = 0;
    if (!parseIntStrict(text, parsed) || parsed < 1 || parsed > 5) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseSize(const string &text, long long &value) {
    long long parsed = 0;
    if (!parseIntStrict(text, parsed) || parsed < 0 || parsed > 1000000000LL) {
        return false;
    }
    value = parsed;
    return true;
}

int parseStatusToken(const string &text) {
    string upper;
    for (size_t i = 0; i < text.size(); i += 1) {
        upper.push_back(static_cast<char>(toupper(static_cast<unsigned char>(text[i]))));
    }
    if (upper == "ALL") {
        return STATUS_ALL;
    }
    if (upper == "DETECTED") {
        return STATUS_DETECTED;
    }
    if (upper == "QUARANTINED") {
        return STATUS_QUARANTINED;
    }
    if (upper == "REMOVED") {
        return STATUS_REMOVED;
    }
    return -1;
}

bool parseLimit(const string &text, int &value) {
    long long parsed = 0;
    if (!parseIntStrict(text, parsed) || parsed < 0 || parsed > 100) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

string statusName(int status) {
    if (status == STATUS_DETECTED) {
        return "DETECTED";
    }
    if (status == STATUS_QUARANTINED) {
        return "QUARANTINED";
    }
    return "REMOVED";
}
