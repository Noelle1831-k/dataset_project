#include "app.hpp"

const char *RACE_LIST[RACE_COUNT] = {"human", "elf", "dwarf", "orc"};
const char *CLASS_LIST[CLASS_COUNT] = {"warrior", "mage", "rogue", "cleric"};
const char *ATTR_LIST[ATTR_COUNT] = {"str", "dex", "int", "vit", "level"};

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> parts;
    std::string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool is_int_tok(const std::string &tok) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        start = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    for (size_t i = start; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

long long to_int_tok(const std::string &tok) {
    if (!is_int_tok(tok)) {
        return 0;
    }
    long long sign = 1;
    size_t start = 0;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    long long acc = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        acc = acc * 10 + (tok[i] - '0');
        if (acc > 1000000000000000LL) {
            acc = 1000000000000000LL;
        }
    }
    return sign * acc;
}

bool is_word_tok(const std::string &tok, int maxlen) {
    if (tok.empty() || (int)tok.size() > maxlen) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch == '_') {
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        return false;
    }
    return true;
}

bool in_range_ll(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int race_index(const std::string &value) {
    for (int i = 0; i < RACE_COUNT; i += 1) {
        if (value == RACE_LIST[i]) {
            return i;
        }
    }
    return -1;
}

int class_index(const std::string &value) {
    for (int i = 0; i < CLASS_COUNT; i += 1) {
        if (value == CLASS_LIST[i]) {
            return i;
        }
    }
    return -1;
}

int attr_index(const std::string &value) {
    for (int i = 0; i < ATTR_COUNT; i += 1) {
        if (value == ATTR_LIST[i]) {
            return i;
        }
    }
    return -1;
}

int *attr_slot(Character &ch, int index) {
    if (index == 0) {
        return &ch.strv;
    }
    if (index == 1) {
        return &ch.dexv;
    }
    if (index == 2) {
        return &ch.intv;
    }
    if (index == 3) {
        return &ch.vitv;
    }
    return &ch.level;
}
