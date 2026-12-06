#include "app.hpp"
#include <cctype>

static std::string trim_copy(const std::string &line) {
    std::size_t begin = 0;
    std::size_t end = line.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

bool parse_line(const std::string &line, std::string &command, std::vector<std::string> &args) {
    std::string text = trim_copy(line);
    if (text.empty()) {
        return false;
    }
    command.clear();
    args.clear();
    std::size_t pos = 0;
    while (pos < text.size()) {
        while (pos < text.size() && std::isspace(static_cast<unsigned char>(text[pos]))) {
            pos += 1;
        }
        if (pos >= text.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < text.size() && !std::isspace(static_cast<unsigned char>(text[pos]))) {
            pos += 1;
        }
        std::string token = text.substr(start, pos - start);
        if (command.empty()) {
            command = token;
        } else {
            args.push_back(token);
        }
    }
    return true;
}

bool parse_int_token(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    bool negative = false;
    std::size_t pos = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        pos = 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    unsigned long long acc = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        unsigned long long digit = static_cast<unsigned long long>(ch - '0');
        if (acc > (9223372036854775807ULL - digit) / 10ULL) {
            return false;
        }
        acc = acc * 10ULL + digit;
        pos += 1;
    }
    if (!negative) {
        value = static_cast<long long>(acc);
    } else {
        value = -static_cast<long long>(acc);
    }
    return true;
}

bool parse_ints(const std::vector<std::string> &args, std::vector<long long> &values) {
    values.clear();
    for (const std::string &token : args) {
        long long number = 0;
        if (!parse_int_token(token, number)) {
            return false;
        }
        values.push_back(number);
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_mode(const std::string &mode) {
    return mode == "fastest" || mode == "shortest" || mode == "balanced";
}

bool argument_count(const std::vector<std::string> &args, std::size_t expected) {
    return args.size() == expected;
}
