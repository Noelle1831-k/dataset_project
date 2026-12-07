#include "app.hpp"

bool is_ident(const string &tok, int limit) {
    if (tok.empty() || (int)tok.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &tok, int lo, int hi, int &value) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long acc = 0;
    for (size_t i = start; i < tok.size(); i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > 1000000000LL) {
            return false;
        }
    }
    if (negative) {
        acc = -acc;
    }
    if (acc < (long long)lo || acc > (long long)hi) {
        return false;
    }
    value = (int)acc;
    return true;
}

bool parse_tags(const string &tok, vector<string> &tags) {
    tags.clear();
    if (tok == "-") {
        return true;
    }
    size_t start = 0;
    while (true) {
        size_t comma = tok.find(',', start);
        string part;
        if (comma == string::npos) {
            part = tok.substr(start);
        } else {
            part = tok.substr(start, comma - start);
        }
        if (!is_ident(part, MAX_ID_LEN)) {
            return false;
        }
        for (size_t i = 0; i < tags.size(); i++) {
            if (tags[i] == part) {
                return false;
            }
        }
        tags.push_back(part);
        if ((int)tags.size() > MAX_TAGS) {
            return false;
        }
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    return true;
}

string tag_text(const vector<string> &tags) {
    if (tags.empty()) {
        return "-";
    }
    string out = tags[0];
    for (size_t i = 1; i < tags.size(); i++) {
        out += ",";
        out += tags[i];
    }
    return out;
}
