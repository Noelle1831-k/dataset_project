#include "app.hpp"
#include <cctype>
#include <sstream>
using namespace std;

static bool isAlnumChar(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

static bool isAlphaChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool isTagChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
           ch == '_' || ch == '-';
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string part;
    while (stream >> part) {
        tokens.push_back(part);
    }
    return tokens;
}

bool parseInteger(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            return false;
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    out = (int)value;
    return true;
}

bool parseId(const string &token) {
    if (token.empty() || token.size() > 16 || !isAlnumChar(token[0])) {
        return false;
    }
    for (size_t i = 1; i < token.size(); ++i) {
        char ch = token[i];
        if (!isAlnumChar(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parseWord(const string &token) {
    if (token.empty() || token.size() > 16 || !isAlphaChar(token[0])) {
        return false;
    }
    for (size_t i = 1; i < token.size(); ++i) {
        char ch = token[i];
        if (!isAlnumChar(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parseInterests(const string &text, vector<string> &out) {
    out.clear();
    if (text.empty()) {
        return false;
    }
    vector<string> parts;
    size_t begin = 0;
    while (begin <= text.size()) {
        size_t comma = text.find(',', begin);
        if (comma == string::npos) {
            parts.push_back(text.substr(begin));
            break;
        }
        parts.push_back(text.substr(begin, comma - begin));
        begin = comma + 1;
    }
    if (parts.empty() || (int)parts.size() > MAX_INTERESTS) {
        return false;
    }
    for (size_t i = 0; i < parts.size(); ++i) {
        if (parts[i].empty() || parts[i].size() > 12) {
            return false;
        }
        string tag = parts[i];
        for (size_t j = 0; j < tag.size(); ++j) {
            tag[j] = (char)tolower((unsigned char)tag[j]);
        }
        if (!isAlnumChar(tag[0])) {
            return false;
        }
        for (size_t j = 1; j < tag.size(); ++j) {
            if (!isTagChar(tag[j])) {
                return false;
            }
        }
        for (size_t j = 0; j < out.size(); ++j) {
            if (out[j] == tag) {
                return false;
            }
        }
        out.push_back(tag);
    }
    return true;
}

bool containsInterest(const Profile &profile, const string &tag) {
    for (size_t i = 0; i < profile.interests.size(); ++i) {
        if (profile.interests[i] == tag) {
            return true;
        }
    }
    return false;
}

string normalizeCity(const string &token) {
    if (!parseWord(token)) {
        return "";
    }
    string city = token;
    for (size_t i = 0; i < city.size(); ++i) {
        city[i] = (char)tolower((unsigned char)city[i]);
    }
    return city;
}
