#include "app.hpp"

using namespace std;

bool is_digits(const string &text) {
    if (text.size() == 0) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' ||
                                     line[pos] == '\r' || line[pos] == '\n')) {
            ++pos;
        }
        if (pos >= line.size()) {
            break;
        }
        string word;
        while (pos < line.size() && !(line[pos] == ' ' || line[pos] == '\t' ||
                                      line[pos] == '\r' || line[pos] == '\n')) {
            word.push_back(line[pos]);
            ++pos;
        }
        tokens.push_back(word);
    }
    return tokens;
}

bool parse_int_token(const string &token, long long &out) {
    if (token.size() == 0) {
        return false;
    }
    long long sign = 1;
    size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        sign = (token[0] == '-') ? -1 : 1;
        start = 1;
    }
    string body = token.substr(start);
    if (!is_digits(body)) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < body.size(); ++i) {
        value = value * 10 + (body[i] - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
    }
    out = sign * value;
    return true;
}

bool parse_pos_id(const string &token, int &out) {
    long long value = 0;
    if (!parse_int_token(token, value)) {
        return false;
    }
    if (value < 1 || value > 2147483647LL) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_slug(const string &token, size_t maxlen) {
    if (token.size() < 1 || token.size() > maxlen) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

int severity_weight(const string &token) {
    if (token == "low") {
        return 10;
    }
    if (token == "med") {
        return 25;
    }
    if (token == "high") {
        return 50;
    }
    if (token == "crit") {
        return 100;
    }
    return -1;
}

string severity_name(int weight) {
    if (weight == 10) {
        return "low";
    }
    if (weight == 25) {
        return "med";
    }
    if (weight == 50) {
        return "high";
    }
    return "crit";
}

bool parse_message(const vector<string> &tokens, size_t start, string &out) {
    if (tokens.size() <= start) {
        return false;
    }
    string joined;
    for (size_t i = start; i < tokens.size(); ++i) {
        if (i > start) {
            joined.push_back(' ');
        }
        joined += tokens[i];
    }
    if (joined.size() < 1 || joined.size() > 200) {
        return false;
    }
    for (size_t i = 0; i < joined.size(); ++i) {
        if (joined[i] < 32 || joined[i] > 126) {
            return false;
        }
    }
    out = joined;
    return true;
}

bool valid_status(const string &token) {
    return token == "open" || token == "resolved";
}

bool valid_tag(const string &token) {
    return valid_slug(token, 16);
}
