#include "app.hpp"

#include <cstdlib>

bool proto_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

std::vector<std::string> proto_words(const std::string &raw) {
    std::vector<std::string> out;
    size_t i = 0;
    while (i < raw.size()) {
        while (i < raw.size() && proto_is_space(raw[i])) {
            i++;
        }
        if (i >= raw.size()) {
            break;
        }
        size_t start = i;
        while (i < raw.size() && !proto_is_space(raw[i])) {
            i++;
        }
        out.push_back(raw.substr(start, i - start));
    }
    return out;
}

int proto_count_words(const std::string &raw) {
    std::vector<std::string> parts = proto_words(raw);
    return (int)parts.size();
}

bool proto_blank(const std::string &line) {
    for (size_t i = 0; i < line.size(); i++) {
        if (!proto_is_space(line[i])) {
            return false;
        }
    }
    return true;
}

int proto_parse_count(const std::string &raw) {
    std::vector<std::string> parts = proto_words(raw);
    if (parts.size() != 1) {
        return -1;
    }
    const std::string &token = parts[0];
    long long value = 0;
    for (size_t i = 0; i < token.size(); i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return -1;
        }
        value = value * 10 + (ch - '0');
        if (value > ID_CEILING) {
            return ID_CEILING;
        }
    }
    return (int)value;
}

void proto_split_head(const std::string &rest, bool &found, std::string &head, std::string &tail) {
    found = false;
    head = "";
    tail = "";
    if (rest.empty()) {
        return;
    }
    size_t idx = 0;
    while (idx < rest.size() && !proto_is_space(rest[idx])) {
        idx++;
    }
    head = rest.substr(0, idx);
    size_t cursor = idx;
    while (cursor < rest.size() && proto_is_space(rest[cursor])) {
        cursor++;
    }
    tail = rest.substr(cursor);
    found = true;
}
