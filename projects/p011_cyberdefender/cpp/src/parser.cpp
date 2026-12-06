#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool parse_integer(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::istringstream stream(text);
    int value = 0;
    char extra = 0;
    if (!(stream >> value)) {
        return false;
    }
    if (stream >> extra) {
        return false;
    }
    out = value;
    return true;
}

bool parse_range(const std::string &text, int low, int high, int &out) {
    int value = 0;
    if (!parse_integer(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool valid_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '.' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_tag(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_sev_conf(const std::string &sev_text, const std::string &conf_text,
                    int &sev, int &conf) {
    int severity = 0;
    int confidence = 0;
    if (!parse_integer(sev_text, severity) || !parse_integer(conf_text, confidence)) {
        return false;
    }
    if (severity < 1 || severity > 5 || confidence < 0 || confidence > 100) {
        return false;
    }
    sev = severity;
    conf = confidence;
    return true;
}
