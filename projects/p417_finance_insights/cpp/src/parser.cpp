#include "app.hpp"

#include <string>

using namespace std;

static const int MAX_ID = 999999;
static const long long MAX_AMOUNT = 1000000000LL;
static const long long MAX_TOP = 1000000000LL;
static const int MAX_CATEGORY = 16;

bool allDigits(const string &text) {
    if (text.size() == 0) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool isLeap(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int daysInMonth(int year, int month) {
    int values[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeap(year)) {
        return 29;
    }
    return values[month - 1];
}

int parseId(const string &text) {
    if (!allDigits(text)) {
        throw ParseError("BAD_ID");
    }
    long long value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > MAX_ID) {
            throw ParseError("BAD_ID");
        }
    }
    if (value < 1) {
        throw ParseError("BAD_ID");
    }
    return static_cast<int>(value);
}

char parseType(const string &text) {
    if (text == "I" || text == "E") {
        return text[0];
    }
    throw ParseError("BAD_TYPE");
}

long long parseAmount(const string &text) {
    if (!allDigits(text)) {
        throw ParseError("BAD_AMOUNT");
    }
    long long value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > MAX_AMOUNT) {
            throw ParseError("BAD_AMOUNT");
        }
    }
    if (value < 1) {
        throw ParseError("BAD_AMOUNT");
    }
    return value;
}

string parseCategory(const string &text) {
    if (text.size() == 0 || static_cast<int>(text.size()) > MAX_CATEGORY) {
        throw ParseError("BAD_CATEGORY");
    }
    if (text[0] < 'a' || text[0] > 'z') {
        throw ParseError("BAD_CATEGORY");
    }
    for (size_t index = 1; index < text.size(); index++) {
        char ch = text[index];
        bool good = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!good) {
            throw ParseError("BAD_CATEGORY");
        }
    }
    return text;
}

int parseDate(const string &text) {
    if (text.size() != 8 || !allDigits(text)) {
        throw ParseError("BAD_DATE");
    }
    int year = stoi(text.substr(0, 4));
    int month = stoi(text.substr(4, 2));
    int day = stoi(text.substr(6, 2));
    if (year < 2000 || year > 2099) {
        throw ParseError("BAD_DATE");
    }
    if (month < 1 || month > 12) {
        throw ParseError("BAD_DATE");
    }
    if (day < 1 || day > daysInMonth(year, month)) {
        throw ParseError("BAD_DATE");
    }
    return year * 10000 + month * 100 + day;
}

char parseFilterType(const string &text) {
    if (text == "ALL") {
        return 'A';
    }
    if (text == "I" || text == "E") {
        return text[0];
    }
    throw ParseError("BAD_FILTER");
}

string parseFilterCategory(const string &text) {
    if (text == "ALL") {
        return "";
    }
    return parseCategory(text);
}

long long parsePositive(const string &text, const string &code) {
    if (!allDigits(text)) {
        throw ParseError(code);
    }
    long long value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > MAX_TOP) {
            throw ParseError(code);
        }
    }
    if (value < 1) {
        throw ParseError(code);
    }
    return value;
}
