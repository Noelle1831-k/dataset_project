#include "app.hpp"

namespace app {

namespace {

std::string trimCopy(const std::string &text) {
    std::size_t begin = text.find_first_not_of(" \t\r\n\v\f");
    if (begin == std::string::npos) {
        return "";
    }
    std::size_t end = text.find_last_not_of(" \t\r\n\v\f");
    return text.substr(begin, end - begin + 1);
}

std::vector<std::string> splitWords(const std::string &text) {
    std::vector<std::string> out;
    std::size_t pos = 0;
    while (pos < text.size()) {
        std::size_t start = text.find_first_not_of(" \t\r\n\v\f", pos);
        if (start == std::string::npos) {
            break;
        }
        std::size_t stop = text.find_first_of(" \t\r\n\v\f", start);
        if (stop == std::string::npos) {
            stop = text.size();
        }
        out.push_back(text.substr(start, stop - start));
        pos = stop;
    }
    return out;
}

std::string upperCopy(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

ParsedLine errorLine(const char *code) {
    ParsedLine line;
    line.kind = KIND_ERR;
    line.code = code;
    return line;
}

}  // namespace

bool parseInt(const std::string &token, long long *out) {
    if (token.empty()) {
        return false;
    }
    std::size_t pos = 0;
    long long sign = 1;
    if (token[pos] == '-' || token[pos] == '+') {
        if (token[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    long long value = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        pos += 1;
    }
    *out = sign * value;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    if (value < low) {
        return false;
    }
    return value <= high;
}

bool capacityOk(int width, int height) {
    if (!inRange(width, 1, MAX_DIM)) {
        return false;
    }
    if (!inRange(height, 1, MAX_DIM)) {
        return false;
    }
    return static_cast<long long>(width) * height <= MAX_CELLS;
}

bool isCommand(const std::string &name) {
    const char *names[8] = {"INIT", "SET", "RECT", "FLOOD", "CROP", "UNDO", "QUERY", "QUIT"};
    for (int i = 0; i < 8; ++i) {
        if (name == names[i]) {
            return true;
        }
    }
    return false;
}

int fixedArity(const std::string &name) {
    if (name == "INIT") {
        return 2;
    }
    if (name == "SET") {
        return 3;
    }
    if (name == "RECT") {
        return 5;
    }
    if (name == "FLOOD") {
        return 3;
    }
    if (name == "CROP") {
        return 4;
    }
    return 0;
}

ParsedLine parseLine(const std::string &line) {
    ParsedLine result;
    result.kind = KIND_SKIP;
    std::string text = trimCopy(line);
    if (text.empty() || text[0] == '#') {
        return result;
    }
    std::vector<std::string> words = splitWords(text);
    std::string name = upperCopy(words[0]);
    if (!isCommand(name)) {
        return errorLine("UNKNOWN_CMD");
    }
    std::vector<std::string> args(words.begin() + 1, words.end());
    if (name == "QUIT") {
        if (!args.empty()) {
            return errorLine("BAD_ARGS");
        }
        result.kind = KIND_QUIT;
        return result;
    }
    if (name == "QUERY") {
        if (args.empty() || args.size() > 2) {
            return errorLine("BAD_ARGS");
        }
        result.kind = KIND_CALL;
        result.cmd = name;
        result.words = args;
        return result;
    }
    if (static_cast<int>(args.size()) != fixedArity(name)) {
        return errorLine("BAD_ARGS");
    }
    for (std::size_t i = 0; i < args.size(); ++i) {
        long long value = 0;
        if (!parseInt(args[i], &value)) {
            return errorLine("BAD_ARGS");
        }
        result.nums.push_back(value);
    }
    result.kind = KIND_CALL;
    result.cmd = name;
    return result;
}

}  // namespace app
