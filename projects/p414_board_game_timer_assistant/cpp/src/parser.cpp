#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> words;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        words.push_back(line.substr(start, index - start));
    }
    return words;
}

bool parse_integer(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    char *end = nullptr;
    errno = 0;
    long long parsed = std::strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0') {
        return false;
    }
    value = parsed;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_player_id(long long value, int count) {
    return value >= 1 && value <= count;
}

bool valid_name(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        int code = static_cast<int>(static_cast<unsigned char>(text[index]));
        bool lower = code >= 97 && code <= 122;
        bool upper = code >= 65 && code <= 90;
        bool digit = code >= 48 && code <= 57;
        if (!lower && !upper && !digit && code != 95 && code != 45) {
            return false;
        }
    }
    return true;
}

ParsedCommand parse_command(const std::string &line) {
    ParsedCommand result;
    result.valid = false;
    std::vector<std::string> words = tokenize(line);
    if (words.empty()) {
        return result;
    }
    result.valid = true;
    result.command = words[0];
    for (size_t index = 0; index < result.command.size(); index += 1) {
        char ch = result.command[index];
        if (ch >= 'a' && ch <= 'z') {
            result.command[index] = static_cast<char>(ch - 32);
        }
    }
    for (size_t index = 1; index < words.size(); index += 1) {
        result.args.push_back(words[index]);
    }
    return result;
}
