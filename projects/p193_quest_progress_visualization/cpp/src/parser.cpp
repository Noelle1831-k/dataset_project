#include "app.hpp"

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const std::string &text, ll &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index == text.size()) {
        return false;
    }
    ll result = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > MAX_ABS) {
            return false;
        }
        index += 1;
    }
    value = negative ? -result : result;
    return true;
}

bool numeric_args(const std::vector<std::string> &tokens, int count,
                  std::vector<ll> &values) {
    if (static_cast<int>(tokens.size()) != count + 1) {
        return false;
    }
    values.clear();
    for (int i = 1; i <= count; i += 1) {
        ll value = 0;
        if (!parse_int(tokens[static_cast<std::size_t>(i)], value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

bool parse_view(const std::vector<std::string> &tokens, ViewRequest &request) {
    if (tokens.size() < 2) {
        return false;
    }
    std::string mode = tokens[1];
    for (std::size_t i = 0; i < mode.size(); i += 1) {
        mode[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(mode[i])));
    }
    request.mode = mode;
    request.value = 0;
    request.has_value = false;
    if (mode == "all" || mode == "active" || mode == "done" || mode == "stats") {
        return tokens.size() == 2;
    }
    if (mode == "id" || mode == "rank") {
        if (tokens.size() != 3) {
            return false;
        }
        ll value = 0;
        if (!parse_int(tokens[2], value)) {
            return false;
        }
        if (mode == "rank" && value < 1) {
            return false;
        }
        request.value = value;
        request.has_value = true;
        return true;
    }
    return false;
}

bool within(ll value, int low, int high) {
    return value >= low && value <= high;
}
