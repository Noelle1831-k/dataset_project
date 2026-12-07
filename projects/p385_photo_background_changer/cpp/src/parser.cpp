#include "app.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

static bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void splitLine(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isSpaceChar(line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isSpaceChar(line[i])) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
}

bool parseIntToken(const std::string &tok, int &value) {
    size_t i = 0;
    int sign = 1;
    if (i < tok.size() && (tok[i] == '+' || tok[i] == '-')) {
        if (tok[i] == '-') {
            sign = -1;
        }
        i += 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long acc = 0;
    for (; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        acc = acc * 10 + (tok[i] - '0');
        if (acc > 100000) {
            return false;
        }
    }
    value = static_cast<int>(sign * acc);
    return true;
}

bool parseIntIn(const std::string &tok, int low, int high, int &value) {
    int parsed = 0;
    if (!parseIntToken(tok, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseIdToken(const std::string &tok, std::string &out) {
    if (tok.size() < 1 || tok.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char c = tok[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') || c == '_';
        if (!ok) {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parseColorToken(const std::string &tok, std::string &out) {
    if (tok.size() < 1 || tok.size() > 8) {
        return false;
    }
    std::string lower;
    for (size_t i = 0; i < tok.size(); i += 1) {
        char c = tok[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9');
        if (!ok) {
            return false;
        }
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
        lower.push_back(c);
    }
    out = lower;
    return true;
}

std::string parseCanvasHeader(const std::vector<std::string> &args, Canvas &target) {
    if (args.size() != 4) {
        return "ARGS";
    }
    if (!parseIdToken(args[0], target.id)) {
        return "SYNTAX";
    }
    if (!parseColorToken(args[3], target.bg)) {
        return "SYNTAX";
    }
    if (!parseIntIn(args[1], 1, 64, target.w) || !parseIntIn(args[2], 1, 64, target.h)) {
        return "RANGE";
    }
    target.newbg = "";
    target.subject = 0;
    target.applied = 0;
    target.version = 0;
    return "";
}

std::string parseRect(const std::vector<std::string> &args, std::string &cid, int &x, int &y, int &rw, int &rh) {
    if (args.size() != 5) {
        return "ARGS";
    }
    if (!parseIdToken(args[0], cid)) {
        return "SYNTAX";
    }
    if (!parseIntToken(args[1], x) || !parseIntToken(args[2], y) ||
        !parseIntToken(args[3], rw) || !parseIntToken(args[4], rh)) {
        return "SYNTAX";
    }
    if (x < 0 || y < 0 || rw < 1 || rh < 1) {
        return "RANGE";
    }
    return "";
}

std::string parseRefine(const std::vector<std::string> &args, std::string &cid, std::string &mode, int &steps) {
    if (args.size() != 3) {
        return "ARGS";
    }
    if (!parseIdToken(args[0], cid)) {
        return "SYNTAX";
    }
    if (args[1] != "grow" && args[1] != "shrink") {
        std::string lower;
        parseColorToken(args[1], lower);
        if (lower != "grow" && lower != "shrink") {
            return "SYNTAX";
        }
        mode = lower;
    } else {
        mode = args[1];
    }
    if (!parseIntIn(args[2], 0, 16, steps)) {
        return "RANGE";
    }
    return "";
}

std::string parseRank(const std::vector<std::string> &args, int &limit, int &floor) {
    if (args.size() < 1 || args.size() > 2) {
        return "ARGS";
    }
    if (!parseIntIn(args[0], 1, 1000, limit)) {
        return "RANGE";
    }
    floor = 0;
    if (args.size() == 2) {
        if (!parseIntIn(args[1], 0, 10000, floor)) {
            return "RANGE";
        }
    }
    return "";
}
