#include "app.hpp"

using namespace std;

vector<string> splitLine(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long result = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > 2147483648LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        result = -result;
    }
    if (result < INT_MIN_VALUE || result > INT_MAX_VALUE) {
        return false;
    }
    value = static_cast<int>(result);
    return true;
}

bool parseBounded(const string &token, int low, int high, int &value) {
    int parsed = 0;
    if (!parseInteger(token, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseMetric(const string &token, int &metric, bool allowTotal) {
    if (token == "speed") {
        metric = SPEED;
        return true;
    }
    if (token == "agility") {
        metric = AGILITY;
        return true;
    }
    if (token == "accuracy") {
        metric = ACCURACY;
        return true;
    }
    if (allowTotal && token == "total") {
        metric = TOTAL;
        return true;
    }
    return false;
}

string metricName(int metric) {
    if (metric == SPEED) {
        return "speed";
    }
    if (metric == AGILITY) {
        return "agility";
    }
    if (metric == ACCURACY) {
        return "accuracy";
    }
    return "total";
}

int metricLimit(int metric) {
    return metric == TOTAL ? 300 : 100;
}

bool validName(const string &name) {
    if (name.empty() || name.size() > 31) {
        return false;
    }
    for (char ch : name) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
