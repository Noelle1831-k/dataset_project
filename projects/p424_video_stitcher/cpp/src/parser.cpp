#include "app.hpp"

std::string err(const std::string &code) {
    return "ERR " + code;
}

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    int n = (int)line.size();
    int i = 0;
    while (i < n) {
        while (i < n && isSpaceChar(line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        int start = i;
        while (i < n && !isSpaceChar(line[i])) {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

bool isIdent(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parseUint(const std::string &text, long long lo, long long hi, int *out) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    long long value = 0;
    for (int i = 0; i < (int)text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483647LL) {
            return false;
        }
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parseDur(const std::string &text, int *out) {
    return parseUint(text, 1, 600000, out);
}

bool parseTier(const std::string &text, int *out) {
    return parseUint(text, 0, 4, out);
}

bool parseTrans(const std::string &text, int *out) {
    return parseUint(text, 0, 3, out);
}

std::string parseClipRecord(const std::vector<std::string> &fields, Clip *out) {
    if (fields.size() < 5) {
        return "ARGS";
    }
    if (!isIdent(fields[0]) || !isIdent(fields[1])) {
        return "NUM";
    }
    int dur = 0;
    int tier = 0;
    int trans = 0;
    if (!parseDur(fields[2], &dur)) {
        return "NUM";
    }
    if (!parseTier(fields[3], &tier)) {
        return "NUM";
    }
    if (!parseTrans(fields[4], &trans)) {
        return "NUM";
    }
    out->id = fields[0];
    out->src = fields[1];
    out->dur = dur;
    out->tier = tier;
    out->trans = trans;
    return "";
}

std::string parseSliceArgs(const std::vector<std::string> &args, int *start, int *count) {
    if (args.empty()) {
        *start = 0;
        *count = -1;
        return "";
    }
    if (args.size() != 2) {
        return "ARGS";
    }
    int a = 0;
    int b = 0;
    if (!parseUint(args[0], 0, 2147483647LL, &a)) {
        return "NUM";
    }
    if (!parseUint(args[1], 0, 2147483647LL, &b)) {
        return "NUM";
    }
    *start = a;
    *count = b;
    return "";
}
