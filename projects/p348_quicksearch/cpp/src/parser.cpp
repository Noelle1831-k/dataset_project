#include "app.hpp"

std::string trimText(const std::string &text) {
    std::size_t start = 0;
    std::size_t end = text.size();
    while (start < end) {
        char ch = text[start];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        ++start;
    }
    while (end > start) {
        char ch = text[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        --end;
    }
    return text.substr(start, end - start);
}

bool tokenizeLine(const std::string &line, std::vector<std::string> &tokens) {
    std::string buf;
    bool inQuote = false;
    bool escaped = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (escaped) {
            buf += ch;
            escaped = false;
        } else if (inQuote && ch == '\\') {
            escaped = true;
        } else if (ch == '"') {
            inQuote = !inQuote;
        } else if (!inQuote && (ch == ' ' || ch == '\t' || ch == '\r')) {
            if (!buf.empty()) {
                tokens.push_back(buf);
                buf.clear();
            }
        } else {
            buf += ch;
        }
    }
    if (escaped || inQuote) {
        return false;
    }
    if (!buf.empty()) {
        tokens.push_back(buf);
    }
    return true;
}

bool isAsciiDigits(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    std::string body = text.substr(start);
    if (!isAsciiDigits(body)) {
        return false;
    }
    long long number = 0;
    for (std::size_t i = 0; i < body.size(); ++i) {
        number = number * 10 + (body[i] - '0');
        if (number > 2147483647LL) {
            return false;
        }
    }
    value = static_cast<int>(sign * number);
    return true;
}

bool textField(const std::string &text, int limit, std::string &value) {
    value = trimText(text);
    if (value.empty() || static_cast<int>(value.size()) > limit) {
        return false;
    }
    return true;
}
