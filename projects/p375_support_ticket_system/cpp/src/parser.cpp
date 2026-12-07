#include "app.hpp"

namespace app {

static const char *STATE_NAMES[STATE_COUNT] = {"OPEN", "PENDING", "RESOLVED", "CLOSED"};

const char *stateAt(int index) {
    if (index < 0 || index >= STATE_COUNT) {
        return "OPEN";
    }
    return STATE_NAMES[index];
}

bool tokenize(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    size_t index = 0;
    while (index < line.size()) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            index += 1;
            continue;
        }
        size_t start = index;
        while (index < line.size()) {
            char inner = line[index];
            if (inner == ' ' || inner == '\t' || inner == '\r' || inner == '\n') {
                break;
            }
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return !tokens.empty();
}

bool parseInteger(const std::string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 10) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = (int)value;
    return true;
}

bool validCode(const std::string &text, int maxLen) {
    if (text.empty() || (int)text.size() > maxLen) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        bool glue = ch == '_' || ch == '-';
        if (!(lower || upper || digit || glue)) {
            return false;
        }
    }
    return true;
}

bool validState(const std::string &text) {
    for (int i = 0; i < STATE_COUNT; i += 1) {
        if (text == STATE_NAMES[i]) {
            return true;
        }
    }
    return false;
}

bool parsePriority(const std::string &text, int &out) {
    return parseInteger(text, 1, 5, out);
}

bool parseMinutes(const std::string &text, int &out) {
    return parseInteger(text, 0, 1000000, out);
}

bool parseK(const std::string &text, int &out) {
    return parseInteger(text, 1, 100, out);
}

std::string makeSubject(const std::vector<std::string> &tokens, size_t from) {
    if (from >= tokens.size()) {
        return "-";
    }
    std::string joined;
    for (size_t i = from; i < tokens.size(); i += 1) {
        if (i > from) {
            joined += "_";
        }
        joined += tokens[i];
    }
    if ((int)joined.size() > MAX_SUBJECT_LEN) {
        joined = joined.substr(0, MAX_SUBJECT_LEN);
    }
    return joined;
}

Outcome makeFail(const std::string &code) {
    Outcome result;
    result.ok = false;
    result.lines.push_back(code);
    return result;
}

Outcome makeOk(const std::string &line) {
    Outcome result;
    result.ok = true;
    result.lines.push_back(line);
    return result;
}

}  // namespace app
