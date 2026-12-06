#include "app.hpp"

int endOf(const Task &task) {
    return task.start + task.duration;
}

static bool validToken(const std::string &tok, int limit) {
    if (tok.empty() || static_cast<int>(tok.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alnum && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

std::string tokenizeLine(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    std::string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    if (out.empty()) {
        return "";
    }
    return out[0];
}

bool parseIntStrict(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long value = 0;
    bool overflow = false;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (!overflow) {
            value = value * 10 + (ch - '0');
            if (value > 2000000000LL) {
                overflow = true;
            }
        }
        i += 1;
    }
    out = overflow ? sign * 2000000000 : static_cast<int>(sign * value);
    return true;
}

bool checkId(const std::string &tok) {
    return validToken(tok, 12);
}

bool checkTitle(const std::string &tok) {
    return validToken(tok, 24);
}

bool checkPriority(int value) {
    return value >= 1 && value <= 5;
}

bool checkSlot(int start, int duration) {
    if (duration < 1) {
        return false;
    }
    if (start < 0 || start >= 1440) {
        return false;
    }
    return start + duration <= 1440;
}

bool checkWindow(int start, int end) {
    return start >= 0 && end <= 1440 && start < end;
}
