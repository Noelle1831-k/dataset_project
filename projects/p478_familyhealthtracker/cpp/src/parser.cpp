#include "app.hpp"

namespace fh {

std::string trim_text(const std::string &line) {
    std::size_t left = 0;
    std::size_t right = line.size();
    while (left < right && std::isspace(static_cast<unsigned char>(line[left]))) {
        left += 1;
    }
    while (right > left && std::isspace(static_cast<unsigned char>(line[right - 1]))) {
        right -= 1;
    }
    return line.substr(left, right - left);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        parts.push_back(line.substr(start, index - start));
    }
    return parts;
}

static bool all_id_chars(const std::string &text) {
    for (char ch : text) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!std::isalnum(value) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool is_member_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    if (text == "ALL" || text == "TOP") {
        return false;
    }
    return all_id_chars(text);
}

bool is_event_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 12) {
        return false;
    }
    return all_id_chars(text);
}

bool is_person_name(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    unsigned char first = static_cast<unsigned char>(text[0]);
    if (!std::isalpha(first)) {
        return false;
    }
    for (std::size_t i = 1; i < text.size(); ++i) {
        unsigned char value = static_cast<unsigned char>(text[i]);
        if (!std::isalnum(value) && text[i] != '_' && text[i] != '-') {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 9) {
        return false;
    }
    for (std::size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    value = std::stoi(text);
    return true;
}

}  // namespace fh
