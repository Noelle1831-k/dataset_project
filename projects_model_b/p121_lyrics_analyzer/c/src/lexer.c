#include "common.h"

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

static bool lex_is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool lex_is_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

void lex_trim_copy(char *dst, size_t cap, const char *src) {
    size_t start = 0;
    size_t end = strlen(src);
    size_t length;
    while (start < end && lex_is_space(src[start])) {
        start++;
    }
    while (end > start && lex_is_space(src[end - 1])) {
        end--;
    }
    length = end - start;
    if (length >= cap) {
        length = cap - 1;
    }
    if (length > 0) {
        memcpy(dst, src + start, length);
    }
    dst[length] = '\0';
}

void lex_lower(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = (char)(text[i] - 'A' + 'a');
        }
    }
}

void lex_upper(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

bool lex_command(const char *line, char *cmd, size_t cmd_cap, char *rest,
                 size_t rest_cap) {
    char body[MAX_LINE];
    size_t cut = 0;
    size_t length;
    lex_trim_copy(body, sizeof body, line);
    if (body[0] == '\0') {
        return false;
    }
    length = strlen(body);
    while (cut < length && body[cut] != ' ' && body[cut] != '\t') {
        cut++;
    }
    if (cut >= cmd_cap) {
        cut = cmd_cap - 1;
    }
    memcpy(cmd, body, cut);
    cmd[cut] = '\0';
    lex_upper(cmd);
    lex_trim_copy(rest, rest_cap, body + (cut < length ? cut : length));
    return true;
}

const char *lex_take_pair(const char *rest, char *key, size_t key_cap,
                          char *value, size_t value_cap,
                          char *remainder, size_t rem_cap) {
    char body[MAX_TEXT];
    char token[MAX_TEXT];
    char *eq;
    size_t cut = 0;
    size_t length;
    lex_trim_copy(body, sizeof body, rest);
    if (body[0] == '\0') {
        return "MISSING_ARG";
    }
    length = strlen(body);
    while (cut < length && body[cut] != ' ' && body[cut] != '\t') {
        cut++;
    }
    if (cut >= sizeof token) {
        cut = sizeof token - 1;
    }
    memcpy(token, body, cut);
    token[cut] = '\0';
    lex_trim_copy(remainder, rem_cap, body + (cut < length ? cut : length));
    eq = strchr(token, '=');
    if (eq == NULL) {
        return "BAD_ARG";
    }
    *eq = '\0';
    if (token[0] == '\0' || eq[1] == '\0') {
        return "MISSING_ARG";
    }
    lex_trim_copy(key, key_cap, token);
    lex_lower(key);
    lex_trim_copy(value, value_cap, eq + 1);
    return NULL;
}

const char *lex_split_pairs(const char *rest, PairBag *bag) {
    char body[MAX_TEXT];
    size_t index = 0;
    size_t length;
    bag->count = 0;
    lex_trim_copy(body, sizeof body, rest);
    if (body[0] == '\0') {
        return "MISSING_ARG";
    }
    length = strlen(body);
    while (index < length) {
        char token[MAX_TEXT];
        char *eq;
        size_t start;
        size_t stop;
        while (index < length && lex_is_space(body[index])) {
            index++;
        }
        start = index;
        while (index < length && !lex_is_space(body[index])) {
            index++;
        }
        stop = index;
        if (stop == start) {
            break;
        }
        if (stop - start >= sizeof token) {
            stop = start + sizeof token - 1;
        }
        memcpy(token, body + start, stop - start);
        token[stop - start] = '\0';
        eq = strchr(token, '=');
        if (eq == NULL) {
            return "BAD_ARG";
        }
        *eq = '\0';
        if (token[0] == '\0' || eq[1] == '\0') {
            return "MISSING_ARG";
        }
        if (bag->count >= MAX_PAIRS) {
            return "BAD_ARG";
        }
        lex_trim_copy(bag->items[bag->count].key, sizeof bag->items[0].key, token);
        lex_lower(bag->items[bag->count].key);
        lex_trim_copy(bag->items[bag->count].value, sizeof bag->items[0].value,
                      eq + 1);
        bag->count++;
    }
    return NULL;
}

const char *lex_pair_get(const PairBag *bag, const char *key) {
    size_t i;
    for (i = 0; i < bag->count; i++) {
        if (strcmp(bag->items[i].key, key) == 0) {
            return bag->items[i].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_int(const char *text, int64_t *out) {
    size_t start = 0;
    int64_t sign = 1;
    int64_t value = 0;
    if (text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (text[start] == '\0') {
        return ST_BAD_ARG;
    }
    while (text[start] != '\0') {
        if (!lex_is_digit(text[start])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (text[start] - '0');
        if (value > 100000000) {
            return ST_BAD_ARG;
        }
        start++;
    }
    *out = sign * value;
    return ST_OK;
}

int lex_tokenize(const char *text, char (*tokens)[MAX_WORD], int max_tokens,
                 int64_t *letters) {
    char buffer[MAX_WORD];
    int length = 0;
    int count = 0;
    size_t i;
    *letters = 0;
    for (i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        if (lex_is_letter(ch)) {
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch - 'A' + 'a');
            }
            if (length < MAX_WORD - 1) {
                buffer[length++] = ch;
            }
        } else if (length > 0) {
            if (count < max_tokens) {
                memcpy(tokens[count], buffer, (size_t)length);
                tokens[count][length] = '\0';
                count++;
                *letters += length;
            }
            length = 0;
        }
    }
    if (length > 0 && count < max_tokens) {
        memcpy(tokens[count], buffer, (size_t)length);
        tokens[count][length] = '\0';
        count++;
        *letters += length;
    }
    return count;
}
