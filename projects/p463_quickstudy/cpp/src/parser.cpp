#include "app.hpp"

constexpr int INT_LIMIT = 1000000000;

std::string qs_trim(const std::string &text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> split_fields(const std::string &text) {
    std::vector<std::string> fields;
    std::string current;
    for (std::size_t index = 0; index < text.size(); ++index) {
        if (text[index] == '|') {
            fields.push_back(qs_trim(current));
            current.clear();
        } else {
            current.push_back(text[index]);
        }
    }
    fields.push_back(qs_trim(current));
    return fields;
}

bool parse_integer(const std::string &text, int &value) {
    std::string token = qs_trim(text);
    if (token.empty()) {
        return false;
    }
    int sign = 1;
    std::size_t index = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long amount = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        amount = amount * 10 + (ch - '0');
        if (amount > INT_LIMIT) {
            return false;
        }
        index += 1;
    }
    value = static_cast<int>(amount) * sign;
    return true;
}

bool valid_token(const std::string &text, int limit) {
    if (text.size() < 1 || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_id(const std::string &text) {
    return valid_token(text, 32);
}

bool valid_category(const std::string &text) {
    return valid_token(text, 30);
}

int parse_range(const std::string &text, int low, int high, bool &ok) {
    int value = 0;
    if (!parse_integer(text, value) || value < low || value > high) {
        ok = false;
        return 0;
    }
    ok = true;
    return value;
}

void command_split(const std::string &line, std::string &command, std::string &payload) {
    std::string text = qs_trim(line);
    command.clear();
    payload.clear();
    if (text.empty()) {
        return;
    }
    std::size_t split_at = text.find_first_of(" \t");
    std::string head = split_at == std::string::npos ? text : text.substr(0, split_at);
    for (std::size_t index = 0; index < head.size(); ++index) {
        command.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(head[index]))));
    }
    if (split_at != std::string::npos) {
        payload = qs_trim(text.substr(split_at + 1));
    }
}
