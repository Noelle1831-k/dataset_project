#include "app.hpp"

namespace {

std::string stripEdge(const std::string &line) {
    int begin = 0;
    int end = static_cast<int>(line.size());
    while (begin < end) {
        char ch = line[begin];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        begin += 1;
    }
    while (end > begin) {
        char ch = line[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

bool asciiDigits(const std::string &body) {
    if (body.empty()) {
        return false;
    }
    for (size_t i = 0; i < body.size(); i += 1) {
        if (body[i] < '0' || body[i] > '9') {
            return false;
        }
    }
    return true;
}

}  // namespace

std::string trimLine(const std::string &line) {
    return stripEdge(line);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    std::string body = stripEdge(line);
    for (size_t i = 0; i < body.size(); i += 1) {
        char ch = body[i];
        if (ch == '\t' || ch == '\r') {
            ch = ' ';
        }
        if (ch == ' ') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool toInt(const std::string &text, int &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size() || !asciiDigits(text.substr(start))) {
        return false;
    }
    long long acc = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        acc = acc * 10 + (text[i] - '0');
        if (acc > INT_LIMIT) {
            return false;
        }
    }
    value = static_cast<int>(negative ? -acc : acc);
    return true;
}

bool isId(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (upper || lower || digit) {
            continue;
        }
        if (ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

bool expectArity(const std::vector<std::string> &args, int low, int high) {
    int count = static_cast<int>(args.size());
    if (count < low) {
        return false;
    }
    return count <= high;
}

int parseIndex(const std::string &text, int limit) {
    int value = 0;
    if (!toInt(text, value)) {
        return -1;
    }
    if (value < 0 || value >= limit) {
        return -1;
    }
    return value;
}
