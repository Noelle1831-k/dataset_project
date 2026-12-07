#include "app.hpp"

namespace jigsaw {

static bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

bool tokenize(const std::string &line, ParsedLine &out) {
    out.cmd = "";
    out.args.clear();
    std::size_t begin = 0;
    std::size_t len = line.size();
    while (begin < len && (line[begin] == ' ' || line[begin] == '\t' || line[begin] == '\r')) {
        begin += 1;
    }
    if (begin >= len) {
        return false;
    }
    std::size_t end = len;
    while (end > begin && (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r')) {
        end -= 1;
    }
    std::vector<std::string> parts;
    std::size_t idx = begin;
    while (idx < end) {
        while (idx < end && (line[idx] == ' ' || line[idx] == '\t')) {
            idx += 1;
        }
        if (idx >= end) {
            break;
        }
        std::size_t start = idx;
        while (idx < end && line[idx] != ' ' && line[idx] != '\t') {
            idx += 1;
        }
        parts.push_back(line.substr(start, idx - start));
    }
    if (parts.empty()) {
        return false;
    }
    out.cmd = parts[0];
    for (std::size_t i = 0; i < out.cmd.size(); ++i) {
        if (out.cmd[i] >= 'a' && out.cmd[i] <= 'z') {
            out.cmd[i] = static_cast<char>(out.cmd[i] - 32);
        }
    }
    for (std::size_t i = 1; i < parts.size(); ++i) {
        out.args.push_back(parts[i]);
    }
    return true;
}

bool isInt(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    for (std::size_t i = start; i < text.size(); ++i) {
        if (!isDigitChar(text[i])) {
            return false;
        }
    }
    return true;
}

int toInt(const std::string &text, bool &ok) {
    ok = false;
    if (!isInt(text)) {
        return 0;
    }
    int sign = 1;
    std::size_t start = 0;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    long long value = 0;
    for (std::size_t i = start; i < text.size(); ++i) {
        value = value * 10 + (text[i] - '0');
        if (value > 2000000000LL) {
            return 0;
        }
    }
    ok = true;
    return static_cast<int>(value) * sign;
}

int parsePositive(const std::string &text, bool &ok) {
    int value = toInt(text, ok);
    if (!ok || value <= 0) {
        ok = false;
        return 0;
    }
    return value;
}

int parseNonneg(const std::string &text, bool &ok) {
    int value = toInt(text, ok);
    if (!ok || value < 0) {
        ok = false;
        return 0;
    }
    return value;
}

int parseRotation(const std::string &text, bool &ok) {
    int value = toInt(text, ok);
    if (!ok) {
        return 0;
    }
    int norm = value % 360;
    if (norm < 0) {
        norm += 360;
    }
    if (norm == 0 || norm == 90 || norm == 180 || norm == 270) {
        return norm;
    }
    ok = false;
    return 0;
}

int parseDelta(const std::string &text, bool &ok) {
    int value = toInt(text, ok);
    if (!ok) {
        return 0;
    }
    if (value == -270 || value == -180 || value == -90) {
        return value;
    }
    if (value == 90 || value == 180 || value == 270) {
        return value;
    }
    ok = false;
    return 0;
}

bool expectCount(const std::vector<std::string> &args, std::size_t count) {
    return args.size() == count;
}

int clampIndex(int value, int limit) {
    if (value < 0 || value >= limit) {
        return -1;
    }
    return value;
}

}  // namespace jigsaw
