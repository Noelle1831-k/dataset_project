#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <sstream>

using namespace std;

static const char *CATEGORIES[4] = {"caterer", "photographer", "decorator", "entertainment"};
static const char *EVENT_TYPES[3] = {"wedding", "conference", "party"};

vector<string> tokenize(const string &line) {
    vector<string> toks;
    istringstream stream(line);
    string tok;
    while (stream >> tok) {
        toks.push_back(tok);
    }
    return toks;
}

bool parse_int(const string &tok, int low, int high, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        if (!isdigit(static_cast<unsigned char>(tok[i]))) {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000LL) {
            value = 1000000000LL;
        }
    }
    if (tok[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_category(const string &tok, string &out) {
    for (int i = 0; i < 4; i += 1) {
        if (tok == CATEGORIES[i]) {
            out = tok;
            return true;
        }
    }
    return false;
}

bool parse_name(const string &tok, string &out) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (static_cast<unsigned char>(ch) >= 128) {
            return false;
        }
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parse_tags(const string &tok, string &out) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (static_cast<unsigned char>(tok[i]) >= 128) {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parse_requirements(const string &tok, vector<string> &out) {
    if (tok.empty()) {
        return false;
    }
    if (tok == "-") {
        out.clear();
        return true;
    }
    out.clear();
    size_t pos = 0;
    while (pos <= tok.size()) {
        size_t comma = tok.find(',', pos);
        string part = tok.substr(pos, comma == string::npos ? string::npos : comma - pos);
        bool known = false;
        for (int i = 0; i < 4; i += 1) {
            if (part == CATEGORIES[i]) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
        if (find(out.begin(), out.end(), part) != out.end()) {
            return false;
        }
        out.push_back(part);
        if (comma == string::npos) {
            break;
        }
        pos = comma + 1;
    }
    sort(out.begin(), out.end());
    return !out.empty();
}

bool parse_event_type(const string &tok, string &out) {
    for (int i = 0; i < 3; i += 1) {
        if (tok == EVENT_TYPES[i]) {
            out = tok;
            return true;
        }
    }
    return false;
}
