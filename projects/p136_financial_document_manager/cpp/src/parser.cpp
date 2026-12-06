#include "app.hpp"

#include <cstdlib>

std::string trim(const std::string &text) {
    int begin = 0;
    int end = static_cast<int>(text.size());
    while (begin < end) {
        char ch = text[begin];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        begin += 1;
    }
    while (end > begin) {
        char ch = text[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    int index = 0;
    int length = static_cast<int>(line.size());
    while (index < length) {
        while (index < length && (line[index] == ' ' || line[index] == '\t' ||
                                 line[index] == '\r' || line[index] == '\n')) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int start = index;
        while (index < length && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    int sign = 1;
    int start = 0;
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    }
    int digits = static_cast<int>(token.size()) - start;
    if (digits < 1 || digits > 10) {
        return false;
    }
    long long total = 0;
    for (int index = start; index < static_cast<int>(token.size()); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
    }
    total *= sign;
    if (total < -2147483648LL || total > 2147483647LL) {
        return false;
    }
    value = static_cast<int>(total);
    return true;
}

static bool asciiWord(const std::string &token, int maxLength) {
    int length = static_cast<int>(token.size());
    if (length < 1 || length > maxLength) {
        return false;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validId(const std::string &token) {
    return asciiWord(token, 12);
}

bool validTag(const std::string &token) {
    return asciiWord(token, 16);
}

static bool leapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

bool validDate(const std::string &token) {
    if (token.size() != 8) {
        return false;
    }
    int value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < 20000101 || value > 21001231) {
        return false;
    }
    int year = value / 10000;
    int month = (value / 100) % 100;
    int day = value % 100;
    if (month < 1 || month > 12) {
        return false;
    }
    int days[12] = {31, leapYear(year) ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return day >= 1 && day <= days[month - 1];
}

bool parseType(const std::string &token, DocType &dtype) {
    if (token == "INVOICE") {
        dtype = DocType::Invoice;
    } else if (token == "RECEIPT") {
        dtype = DocType::Receipt;
    } else if (token == "PAYMENT") {
        dtype = DocType::Payment;
    } else if (token == "TAX") {
        dtype = DocType::Tax;
    } else {
        return false;
    }
    return true;
}

bool parseTypeOrAll(const std::string &token, bool &isAll, DocType &dtype) {
    if (token == "ALL") {
        isAll = true;
        return true;
    }
    isAll = false;
    return parseType(token, dtype);
}

bool validAmount(const std::string &token, int &amount) {
    if (!parseInteger(token, amount)) {
        return false;
    }
    return amount >= 0 && amount <= MAX_AMOUNT;
}

bool validK(const std::string &token, int &k) {
    if (!parseInteger(token, k)) {
        return false;
    }
    return k >= 1 && k <= 1000;
}

const char *typeName(DocType dtype) {
    if (dtype == DocType::Invoice) {
        return "INVOICE";
    }
    if (dtype == DocType::Receipt) {
        return "RECEIPT";
    }
    if (dtype == DocType::Payment) {
        return "PAYMENT";
    }
    return "TAX";
}
