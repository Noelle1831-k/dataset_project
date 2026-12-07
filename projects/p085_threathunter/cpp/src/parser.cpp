#include "app.hpp"

namespace th {

const char *const CATEGORY_NAMES[CATEGORY_COUNT] = {
    "malware", "phishing", "exfil", "lateral", "recon", "c2"
};

const int CATEGORY_WEIGHTS[CATEGORY_COUNT] = {50, 15, 40, 25, 10, 35};

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t') {
        return true;
    }
    if (ch == '\r' || ch == '\n') {
        return true;
    }
    return false;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && is_space_char(line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && !is_space_char(line[i])) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

bool is_digit_run(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parse_integer(const std::string &text, int low, int high, int &out) {
    std::string body = text;
    int sign = 1;
    if (!body.empty() && (body[0] == '-' || body[0] == '+')) {
        if (body[0] == '-') {
            sign = -1;
        }
        body = body.substr(1);
    }
    if (!is_digit_run(body)) {
        return false;
    }
    if (body.size() > DIGIT_CAP) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = 0; i < body.size(); i += 1) {
        value = value * 10 + (body[i] - '0');
    }
    value *= sign;
    if (value < (long long)low || value > (long long)high) {
        return false;
    }
    out = (int)value;
    return true;
}

bool valid_host(const std::string &text) {
    if (text.empty() || text.size() > HOST_MAX) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '-' || ch == '_' || ch == '.') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_category(const std::string &text) {
    for (int i = 0; i < CATEGORY_COUNT; i += 1) {
        if (text == CATEGORY_NAMES[i]) {
            return true;
        }
    }
    return false;
}

int category_weight(const std::string &cat) {
    int weight = 0;
    for (int i = 0; i < CATEGORY_COUNT; i += 1) {
        if (cat == CATEGORY_NAMES[i]) {
            weight = CATEGORY_WEIGHTS[i];
            break;
        }
    }
    return weight;
}

}  // namespace th
