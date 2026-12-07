#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize_line(const char *line, TokenList *out) {
    out->count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        size_t start = i;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            i += 1;
        }
        size_t len = i - start;
        if (len >= TOKEN_LEN) {
            len = TOKEN_LEN - 1;
        }
        if (len > 0) {
            memcpy(out->items[out->count], line + start, len);
            out->items[out->count][len] = '\0';
            out->count += 1;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
    }
    return out->count;
}

int parse_int(const char *text, long long *value) {
    if (text[0] == '\0') {
        return 0;
    }
    size_t i = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        i = 1;
    } else if (text[0] == '+') {
        i = 1;
    }
    if (text[i] == '\0') {
        return 0;
    }
    long long acc = 0;
    while (text[i] != '\0') {
        if (!is_digit_char(text[i])) {
            return 0;
        }
        acc = acc * 10 + (text[i] - '0');
        if (acc > 1000000000000000LL) {
            return 0;
        }
        i += 1;
    }
    *value = sign * acc;
    return 1;
}

int valid_class(const char *cls) {
    return strcmp(cls, "tank") == 0 || strcmp(cls, "healer") == 0 ||
           strcmp(cls, "dps") == 0 || strcmp(cls, "mage") == 0 ||
           strcmp(cls, "rogue") == 0 || strcmp(cls, "support") == 0;
}

int valid_name(const char *name) {
    size_t len = strlen(name);
    if (len < 1 || len > 16) {
        return 0;
    }
    size_t i = 0;
    while (name[i] != '\0') {
        char ch = name[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        if (!alpha && !is_digit_char(ch) && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int parse_add(const TokenList *tokens, AddArgs *out) {
    if (tokens->count != 6) {
        return 0;
    }
    long long id = 0;
    long long power = 0;
    long long synergy = 0;
    if (!parse_int(tokens->items[1], &id) ||
        !parse_int(tokens->items[4], &power) ||
        !parse_int(tokens->items[5], &synergy)) {
        return 0;
    }
    if (!in_range(id, 1, 9999) || !valid_name(tokens->items[2])) {
        return 0;
    }
    if (!in_range(power, 0, 999) || !in_range(synergy, 0, 999)) {
        return 0;
    }
    out->id = (int)id;
    snprintf(out->name, NAME_LEN, "%s", tokens->items[2]);
    snprintf(out->cls, CLASS_LEN, "%s", tokens->items[3]);
    out->power = (int)power;
    out->synergy = (int)synergy;
    return 1;
}

int parse_set(const TokenList *tokens, SetArgs *out) {
    if (tokens->count != 4) {
        return 0;
    }
    long long id = 0;
    long long power = 0;
    long long synergy = 0;
    if (!parse_int(tokens->items[1], &id) ||
        !parse_int(tokens->items[2], &power) ||
        !parse_int(tokens->items[3], &synergy)) {
        return 0;
    }
    if (!in_range(id, 1, 9999)) {
        return 0;
    }
    if (!in_range(power, 0, 999) || !in_range(synergy, 0, 999)) {
        return 0;
    }
    out->id = (int)id;
    out->power = (int)power;
    out->synergy = (int)synergy;
    return 1;
}

int parse_maxsize(const TokenList *tokens, long long *value) {
    if (tokens->count != 2) {
        return 0;
    }
    return parse_int(tokens->items[1], value);
}

int parse_top(const TokenList *tokens, long long *value) {
    if (tokens->count != 2) {
        return 0;
    }
    return parse_int(tokens->items[1], value);
}
