#include "app.hpp"

static bool all_digits(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (std::size_t i = 0; i <= line.size(); i += 1) {
        bool blank = i == line.size();
        if (!blank) {
            char ch = line[i];
            blank = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
                    ch == '\v' || ch == '\f';
        }
        if (blank) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(line[i]);
        }
    }
    return tokens;
}

int parse_int(const string &token, int lo, int hi) {
    int sign = 1;
    string body = token;
    if (!body.empty() && body[0] == '-') {
        sign = -1;
        body = body.substr(1);
    } else if (!body.empty() && body[0] == '+') {
        throw AppError("ARG");
    }
    if (!all_digits(body)) {
        throw AppError("ARG");
    }
    if (body.size() > 12) {
        throw AppError("ARG");
    }
    long long value = std::strtoll(body.c_str(), NULL, 10);
    value *= sign;
    if (value < lo || value > hi) {
        throw AppError("ARG");
    }
    return static_cast<int>(value);
}

string parse_id(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > ID_LIMIT) {
        throw AppError("ID");
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool ok = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= 'A' && ch <= 'Z') || ch == '_' || ch == '-';
        if (!ok) {
            throw AppError("ID");
        }
    }
    return token;
}

string parse_name(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > NAME_LIMIT) {
        throw AppError("ARG");
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        int code = static_cast<int>(static_cast<unsigned char>(token[i]));
        if (code < 33 || code > 126) {
            throw AppError("ARG");
        }
    }
    return token;
}

static string lower_copy(const string &token) {
    string low = token;
    for (std::size_t i = 0; i < low.size(); i += 1) {
        if (low[i] >= 'A' && low[i] <= 'Z') {
            low[i] = static_cast<char>(low[i] - 'A' + 'a');
        }
    }
    return low;
}

string parse_mode(const string &token) {
    string low = lower_copy(token);
    const char *known[] = {"walk", "bike", "bus", "train", "car", "ferry"};
    for (int i = 0; i < 6; i += 1) {
        if (low == known[i]) {
            return low;
        }
    }
    throw AppError("ARG");
}

string parse_field(const string &token) {
    string low = lower_copy(token);
    const char *known[] = {"name", "mode", "start", "end", "dist", "cost"};
    for (int i = 0; i < 6; i += 1) {
        if (low == known[i]) {
            return low;
        }
    }
    throw AppError("ARG");
}

string parse_key(const string &token) {
    string low = lower_copy(token);
    const char *known[] = {"cost", "dist", "dur", "value"};
    for (int i = 0; i < 4; i += 1) {
        if (low == known[i]) {
            return low;
        }
    }
    throw AppError("ARG");
}

int parse_optional_int(const string &token, int lo, int hi, bool &wild) {
    if (token == "*") {
        wild = true;
        return 0;
    }
    wild = false;
    return parse_int(token, lo, hi);
}

void require_args(const vector<string> &args, std::size_t count) {
    if (args.size() != count) {
        throw AppError("SYNTAX");
    }
}
