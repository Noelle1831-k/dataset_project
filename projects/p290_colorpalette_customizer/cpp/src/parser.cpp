#include "app.hpp"

static bool ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static int hex_value(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }
    return -1;
}

std::string clean_line(const std::string &line) {
    std::size_t begin = 0;
    std::size_t end = line.size();
    while (begin < end && (line[begin] == ' ' || line[begin] == '\t' || line[begin] == '\r')) {
        begin += 1;
    }
    while (end > begin && (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r')) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && (line[index] == ' ' || line[index] == '\t')) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const std::string &text, long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long result = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > 1000000) {
            return false;
        }
        index += 1;
    }
    value = negative ? -result : result;
    return true;
}

bool in_range(long value, long low, long high) {
    return value >= low && value <= high;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (!ascii_letter(ch) && !ascii_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_name(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (!ascii_letter(ch) && !ascii_digit(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_hex(const std::string &text, int &r, int &g, int &b) {
    if (text.size() != 7 || text[0] != '#') {
        return false;
    }
    int values[3];
    std::size_t cursor = 1;
    for (int part = 0; part < 3; part += 1) {
        int high = hex_value(text[cursor]);
        int low = hex_value(text[cursor + 1]);
        if (high < 0 || low < 0) {
            return false;
        }
        values[part] = high * 16 + low;
        cursor += 2;
    }
    r = values[0];
    g = values[1];
    b = values[2];
    return true;
}

std::string format_hex(int r, int g, int b) {
    char buffer[8];
    std::snprintf(buffer, sizeof(buffer), "#%02X%02X%02X", r, g, b);
    return std::string(buffer);
}
