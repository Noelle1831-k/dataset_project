#include "app.hpp"

using namespace std;

vector<string> splitLine(const string &line) {
    vector<string> parts;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

int parseInteger(const string &token, int low, int high) {
    if (token.empty()) {
        throw CommandError("ARG");
    }
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '+' || token[pos] == '-') {
        negative = token[pos] == '-';
        pos += 1;
    }
    if (pos == token.size()) {
        throw CommandError("ARG");
    }
    long long value = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            throw CommandError("ARG");
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            value = 1000000000001LL;
        }
        pos += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low) {
        throw CommandError("RANGE");
    }
    if (value > high) {
        throw CommandError("RANGE");
    }
    return static_cast<int>(value);
}

bool validToken(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

string normalizeUpper(const string &token) {
    string result = token;
    for (size_t i = 0; i < result.size(); i += 1) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}

string parseRole(const string &token) {
    string role = normalizeUpper(token);
    if (role != "DEV" && role != "OPS" && role != "SALES" && role != "HR") {
        throw CommandError("ROLE");
    }
    return role;
}

string parseTask(const string &token) {
    string task = normalizeUpper(token);
    if (task != "IDLE" && task != "DEV" && task != "OPS" && task != "SALES"
        && task != "SUPPORT" && task != "HR") {
        throw CommandError("TASK");
    }
    return task;
}

int clampInt(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int taskBonus(const string &task) {
    if (task == "DEV") {
        return 5;
    }
    if (task == "OPS") {
        return 3;
    }
    if (task == "SALES") {
        return 4;
    }
    if (task == "SUPPORT") {
        return 2;
    }
    if (task == "HR") {
        return 1;
    }
    return 0;
}
