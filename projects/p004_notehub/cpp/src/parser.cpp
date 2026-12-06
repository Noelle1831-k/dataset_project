#include "app.hpp"

const std::vector<std::string> LANGS = {
    "py", "js", "cpp", "c", "java", "go", "rust", "ts"
};

bool isToken(const std::string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_TITLE) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, int low, int high, int &value) {
    if (text.empty()) {
        return false;
    }
    int pos = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos == static_cast<int>(text.size())) {
        return false;
    }
    long long parsed = 0;
    while (pos < static_cast<int>(text.size())) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    parsed *= sign;
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseLang(const std::string &text, bool wildcard, std::string &value) {
    if (wildcard && text == "*") {
        value = text;
        return true;
    }
    for (std::size_t i = 0; i < LANGS.size(); ++i) {
        if (LANGS[i] == text) {
            value = text;
            return true;
        }
    }
    return false;
}

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

std::string commandName(const std::vector<std::string> &parts) {
    if (parts.empty()) {
        return "";
    }
    std::string name = parts[0];
    for (std::size_t i = 0; i < name.size(); ++i) {
        if (name[i] >= 'a' && name[i] <= 'z') {
            name[i] = static_cast<char>(name[i] - 32);
        }
    }
    return name;
}
