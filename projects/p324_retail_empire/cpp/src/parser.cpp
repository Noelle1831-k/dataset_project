#include "app.hpp"

static bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> words;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpace(line[index])) {
            index += 1;
        }
        std::size_t start = index;
        while (index < line.size() && !isSpace(line[index])) {
            index += 1;
        }
        if (index > start) {
            words.push_back(line.substr(start, index - start));
        }
    }
    return words;
}

bool isKnownCommand(const std::string &verb) {
    static const char *names[] = {
        "INIT", "ADD", "PRICE", "BUY", "MARKET",
        "STEP", "UNDO", "RANK", "STATS", "QUIT"
    };
    for (std::size_t i = 0; i < sizeof(names) / sizeof(names[0]); i += 1) {
        if (verb == names[i]) {
            return true;
        }
    }
    return false;
}

bool parseInteger(const std::string &token, long long low, long long high,
                  const std::string &code, long long &value, std::string &err) {
    std::size_t begin = 0;
    std::size_t end = token.size();
    while (begin < end && isSpace(token[begin])) {
        begin += 1;
    }
    while (end > begin && isSpace(token[end - 1])) {
        end -= 1;
    }
    if (begin == end) {
        err = code;
        return false;
    }
    std::string text = token.substr(begin, end - begin);
    std::size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= text.size()) {
        err = "ERR INT";
        return false;
    }
    long long acc = 0;
    for (std::size_t i = pos; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            err = "ERR INT";
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 1000000000000LL) {
            err = code;
            return false;
        }
    }
    acc = sign * acc;
    if (acc < low || acc > high) {
        err = code;
        return false;
    }
    value = acc;
    return true;
}

bool parseWord(const std::string &token, std::size_t maxLen, std::string &value,
               std::string &err) {
    std::size_t begin = 0;
    std::size_t end = token.size();
    while (begin < end && isSpace(token[begin])) {
        begin += 1;
    }
    while (end > begin && isSpace(token[end - 1])) {
        end -= 1;
    }
    if (begin == end || end - begin > maxLen) {
        err = "ERR ARGS";
        return false;
    }
    std::string text = token.substr(begin, end - begin);
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (text[i] == '|' || text[i] == ',') {
            err = "ERR ARGS";
            return false;
        }
    }
    value = text;
    return true;
}

bool expectArgs(const std::vector<std::string> &args, std::size_t count,
                std::string &err) {
    if (args.size() != count) {
        err = "ERR ARGS";
        return false;
    }
    return true;
}
