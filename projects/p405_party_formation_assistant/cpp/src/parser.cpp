#include "app.hpp"

static bool isDigitCode(char ch) {
    return ch >= '0' && ch <= '9';
}

bool tokenize(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return !tokens.empty();
}

bool parseInt(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long acc = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        if (!isDigitCode(text[i])) {
            return false;
        }
        acc = acc * 10 + (text[i] - '0');
        if (acc > 1000000000000000LL) {
            return false;
        }
    }
    value = sign * acc;
    return true;
}

bool validClass(const std::string &cls) {
    return cls == "tank" || cls == "healer" || cls == "dps" ||
           cls == "mage" || cls == "rogue" || cls == "support";
}

bool validName(const std::string &name) {
    if (name.size() < 1 || name.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < name.size(); i += 1) {
        char ch = name[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        if (alpha || isDigitCode(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool parseAdd(const std::vector<std::string> &tokens, AddArgs &out) {
    if (tokens.size() != 6) {
        return false;
    }
    long long id = 0;
    long long power = 0;
    long long synergy = 0;
    if (!parseInt(tokens[1], id) || !parseInt(tokens[4], power) || !parseInt(tokens[5], synergy)) {
        return false;
    }
    if (!inRange(id, 1, 9999)) {
        return false;
    }
    if (!validName(tokens[2])) {
        return false;
    }
    if (!inRange(power, 0, 999) || !inRange(synergy, 0, 999)) {
        return false;
    }
    out.id = static_cast<int>(id);
    out.name = tokens[2];
    out.cls = tokens[3];
    out.power = static_cast<int>(power);
    out.synergy = static_cast<int>(synergy);
    return true;
}

bool parseSet(const std::vector<std::string> &tokens, SetArgs &out) {
    if (tokens.size() != 4) {
        return false;
    }
    long long id = 0;
    long long power = 0;
    long long synergy = 0;
    if (!parseInt(tokens[1], id) || !parseInt(tokens[2], power) || !parseInt(tokens[3], synergy)) {
        return false;
    }
    if (!inRange(id, 1, 9999)) {
        return false;
    }
    if (!inRange(power, 0, 999) || !inRange(synergy, 0, 999)) {
        return false;
    }
    out.id = static_cast<int>(id);
    out.power = static_cast<int>(power);
    out.synergy = static_cast<int>(synergy);
    return true;
}

bool parseMaxsize(const std::vector<std::string> &tokens, long long &value) {
    if (tokens.size() != 2) {
        return false;
    }
    return parseInt(tokens[1], value);
}

bool parseTop(const std::vector<std::string> &tokens, long long &value) {
    if (tokens.size() != 2) {
        return false;
    }
    return parseInt(tokens[1], value);
}
