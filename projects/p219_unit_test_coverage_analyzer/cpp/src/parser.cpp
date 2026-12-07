#include "app.hpp"
#include <vector>
#include <string>

using namespace std;

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    return ch == '\r' || ch == '\v' || ch == '\f';
}

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isSpaceChar(line[i])) {
            i++;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isSpaceChar(line[i])) {
            i++;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parseInteger(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (; i < tok.size(); i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000000000LL) {
            value = 100000000000000LL;
        }
    }
    out = (tok[0] == '-') ? -value : value;
    return true;
}

bool validId(const string &tok) {
    if (tok.empty() || (int)tok.size() > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!ok) {
            ok = (ch >= '0' && ch <= '9') || ch == '_';
        }
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool inLineBounds(long long value, int total) {
    return value >= 1 && value <= (long long)total;
}

bool parseTestArgs(const vector<string> &args, TestCase &out) {
    if (args.size() != 4) {
        return false;
    }
    if (!validId(args[0]) || !validId(args[1])) {
        return false;
    }
    long long lo = 0;
    long long hi = 0;
    if (!parseInteger(args[2], lo) || !parseInteger(args[3], hi)) {
        return false;
    }
    if (lo > 2147483647LL || hi > 2147483647LL) {
        return false;
    }
    out.tid = args[0];
    out.fid = args[1];
    out.lo = (int)lo;
    out.hi = (int)hi;
    return true;
}
