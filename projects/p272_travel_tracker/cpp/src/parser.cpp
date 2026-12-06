#include "app.hpp"

#include <cstddef>

static bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool tokenize(const string &line, vector<string> &tokens) {
    tokens.clear();
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isSpace(line[pos])) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !isSpace(line[pos])) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return !tokens.empty();
}

bool parseIntStrict(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
        if (token.size() == 1) {
            return false;
        }
    }
    long long total = 0;
    for (; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000000000LL) {
            return false;
        }
    }
    value = negative ? -total : total;
    return true;
}

bool validName(const string &token, int limit) {
    if (token.empty() || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

static void boundsOf(const string &field, long long &low, long long &high) {
    low = 0;
    high = 0;
    if (field == "year") {
        low = 1900;
        high = 2100;
    } else if (field == "days") {
        low = 1;
        high = 365;
    } else if (field == "rating") {
        low = 0;
        high = 100;
    } else if (field == "cost") {
        low = 0;
        high = 10000000;
    }
}

bool inBounds(const string &field, long long value) {
    long long low = 0;
    long long high = 0;
    boundsOf(field, low, high);
    return value >= low && value <= high;
}

string validateField(const string &field, const string &token,
                     string &textValue, long long &numValue) {
    if (field == "dest") {
        if (!validName(token, 24)) {
            return "ERR DOMAIN";
        }
        textValue = token;
        numValue = 0;
        return "";
    }
    if (field != "year" && field != "days" && field != "rating" && field != "cost") {
        return "ERR ARG";
    }
    if (!parseIntStrict(token, numValue)) {
        return "ERR SYNTAX";
    }
    if (!inBounds(field, numValue)) {
        return "ERR DOMAIN";
    }
    textValue = "";
    return "";
}

bool validateAdd(const vector<string> &argv, Trip &trip, string &error) {
    if (argv.size() != 6) {
        error = "ERR SYNTAX";
        return false;
    }
    if (!validName(argv[0], 16) || !validName(argv[1], 24)) {
        error = "ERR DOMAIN";
        return false;
    }
    long long year = 0;
    long long days = 0;
    long long rating = 0;
    long long cost = 0;
    if (!parseIntStrict(argv[2], year) || !parseIntStrict(argv[3], days) ||
        !parseIntStrict(argv[4], rating) || !parseIntStrict(argv[5], cost)) {
        error = "ERR SYNTAX";
        return false;
    }
    if (!inBounds("year", year) || !inBounds("days", days) ||
        !inBounds("rating", rating) || !inBounds("cost", cost)) {
        error = "ERR DOMAIN";
        return false;
    }
    trip.id = argv[0];
    trip.dest = argv[1];
    trip.year = static_cast<int>(year);
    trip.days = static_cast<int>(days);
    trip.rating = static_cast<int>(rating);
    trip.cost = static_cast<int>(cost);
    error = "";
    return true;
}
