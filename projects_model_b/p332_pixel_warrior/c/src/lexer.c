#include "common.h"

static bool lex_space(char ch) {
    return isspace((unsigned char)ch) != 0;
}

void lex_split(const char *line, ParsedLine *out) {
    char buffer[MAX_LINE];
    size_t len = strlen(line);
    size_t begin = 0;
    size_t end = 0;
    char tokens[MAX_TOKENS][VAL_LEN];
    int token_count = 0;
    char *cursor = NULL;

    memset(out, 0, sizeof(*out));
    if (len >= sizeof(buffer)) {
        len = sizeof(buffer) - 1;
    }
    memcpy(buffer, line, len);
    buffer[len] = '\0';
    while (buffer[begin] != '\0' && lex_space(buffer[begin])) {
        begin += 1;
    }
    end = strlen(buffer);
    while (end > begin && lex_space(buffer[end - 1])) {
        end -= 1;
    }
    if (begin == end) {
        out->empty = true;
        return;
    }
    memmove(buffer, buffer + begin, end - begin);
    buffer[end - begin] = '\0';
    cursor = buffer;
    while (*cursor != '\0') {
        char *start = NULL;
        size_t tlen = 0;
        while (*cursor != '\0' && lex_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !lex_space(*cursor)) {
            cursor += 1;
        }
        tlen = (size_t)(cursor - start);
        if (tlen >= VAL_LEN || token_count >= MAX_TOKENS) {
            out->bad_syntax = true;
            return;
        }
        memcpy(tokens[token_count], start, tlen);
        tokens[token_count][tlen] = '\0';
        token_count += 1;
    }
    if (strlen(tokens[0]) >= sizeof(out->command)) {
        out->bad_syntax = true;
        return;
    }
    strcpy(out->command, tokens[0]);
    for (char *p = out->command; *p != '\0'; p += 1) {
        char ch = *p;
        if (ch >= 'a' && ch <= 'z') {
            *p = (char)(ch - 32);
        } else if (ch < 'A' || ch > 'Z') {
            out->bad_syntax = true;
        }
    }
    if (out->bad_syntax) {
        return;
    }
    for (int i = 1; i < token_count; i += 1) {
        char *eq = strchr(tokens[i], '=');
        size_t key_len = 0;
        size_t value_len = 0;
        if (eq == NULL || eq == tokens[i] || eq[1] == '\0') {
            out->bad_syntax = true;
            return;
        }
        key_len = (size_t)(eq - tokens[i]);
        value_len = strlen(eq + 1);
        if (key_len >= KEY_LEN || value_len >= VAL_LEN || out->argc >= MAX_ARGS) {
            out->bad_syntax = true;
            return;
        }
        for (int j = 0; j < out->argc; j += 1) {
            if (strlen(out->args[j].key) == key_len &&
                strncmp(out->args[j].key, tokens[i], key_len) == 0) {
                out->bad_syntax = true;
                return;
            }
        }
        memcpy(out->args[out->argc].key, tokens[i], key_len);
        out->args[out->argc].key[key_len] = '\0';
        memcpy(out->args[out->argc].value, eq + 1, value_len);
        out->args[out->argc].value[value_len] = '\0';
        out->argc += 1;
    }
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *value) {
    const char *p = raw;
    bool negative = false;
    int64_t acc = 0;
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    if (*p == '-') {
        negative = true;
        p += 1;
    }
    if (*p == '\0') {
        return false;
    }
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return false;
        }
        acc = acc * 10 + (*p - '0');
        if (acc > high) {
            return false;
        }
        p += 1;
    }
    if (negative) {
        acc = -acc;
    }
    if (acc < low) {
        return false;
    }
    *value = acc;
    return true;
}

const char *lex_get(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->argc; i += 1) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

bool lex_exactly(const ParsedLine *line, const char **required, int req_count,
                 const char **optional, int opt_count) {
    bool allowed = false;
    for (int i = 0; i < req_count; i += 1) {
        if (lex_get(line, required[i]) == NULL) {
            return false;
        }
    }
    for (int i = 0; i < line->argc; i += 1) {
        allowed = false;
        for (int r = 0; r < req_count; r += 1) {
            if (strcmp(line->args[i].key, required[r]) == 0) {
                allowed = true;
            }
        }
        for (int o = 0; o < opt_count; o += 1) {
            if (strcmp(line->args[i].key, optional[o]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    return true;
}
