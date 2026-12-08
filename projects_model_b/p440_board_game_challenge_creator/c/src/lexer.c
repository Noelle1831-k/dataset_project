#include "common.h"

static bool valid_literal(const char *text) {
    size_t index = 0;
    if (text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return true;
}

void lex_tokenize(const char *raw, Line *line) {
    char work[1024];
    memset(line, 0, sizeof(Line));
    line->code = ST_OK;
    snprintf(work, sizeof(work), "%s", raw);
    char *head = strtok(work, " \t\r\n");
    if (head == NULL) {
        line->code = ST_EMPTY;
        return;
    }
    for (size_t i = 0; head[i] != '\0'; ++i) {
        if (head[i] < 'A' || head[i] > 'Z') {
            line->code = ST_SYNTAX;
            return;
        }
    }
    snprintf(line->cmd, sizeof(line->cmd), "%s", head);
    char *token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *cut = strchr(token, '=');
        if (cut == NULL || cut == token || cut[1] == '\0' || strchr(cut + 1, '=') != NULL) {
            line->code = ST_SYNTAX;
            return;
        }
        *cut = '\0';
        const char *key = token;
        const char *value = cut + 1;
        for (size_t i = 0; key[i] != '\0'; ++i) {
            bool ok = (key[i] >= 'a' && key[i] <= 'z') || key[i] == '_';
            if (!ok) {
                line->code = ST_SYNTAX;
                return;
            }
        }
        if (line->count >= 12 || strlen(key) >= sizeof(line->keys[0]) ||
            strlen(value) >= sizeof(line->vals[0])) {
            line->code = ST_SYNTAX;
            return;
        }
        for (int i = 0; i < line->count; ++i) {
            if (strcmp(line->keys[i], key) == 0) {
                line->code = ST_SYNTAX;
                return;
            }
        }
        snprintf(line->keys[line->count], sizeof(line->keys[0]), "%s", key);
        snprintf(line->vals[line->count], sizeof(line->vals[0]), "%s", value);
        line->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    line->ok = true;
}

const char *lex_value(const Line *line, const char *key) {
    for (int i = 0; i < line->count; ++i) {
        if (strcmp(line->keys[i], key) == 0) {
            return line->vals[i];
        }
    }
    return NULL;
}

bool lex_int_field(const Line *line, const char *key, int64_t low, int64_t high,
                   int64_t *out, StatusCode *code, bool required) {
    const char *text = lex_value(line, key);
    if (text == NULL) {
        *code = required ? ST_BAD_ARG : ST_OK;
        return !required;
    }
    if (!valid_literal(text)) {
        *code = ST_BAD_ARG;
        return false;
    }
    bool negative = text[0] == '-';
    int64_t value = 0;
    for (size_t i = negative ? 1 : 0; text[i] != '\0'; ++i) {
        int64_t digit = text[i] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            *code = ST_RANGE;
            return false;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        *code = ST_RANGE;
        return false;
    }
    *out = value;
    *code = ST_OK;
    return true;
}

bool lex_word_field(const Line *line, const char *key, const char *const *allowed,
                    int allowed_count, char *out, size_t cap, StatusCode *code,
                    bool required) {
    const char *text = lex_value(line, key);
    if (text == NULL) {
        *code = required ? ST_BAD_ARG : ST_OK;
        return !required;
    }
    for (int i = 0; i < allowed_count; ++i) {
        if (strcmp(allowed[i], text) == 0) {
            snprintf(out, cap, "%s", text);
            *code = ST_OK;
            return true;
        }
    }
    *code = ST_BAD_ARG;
    return false;
}

bool lex_no_extra(const Line *line, const char *const *allowed, int allowed_count) {
    for (int i = 0; i < line->count; ++i) {
        bool found = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(line->keys[i], allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool lex_pattern_id(const char *text, size_t max_len) {
    size_t length = strlen(text);
    if (length == 0 || length > max_len) {
        return false;
    }
    if (!(text[0] >= 'a' && text[0] <= 'z')) {
        return false;
    }
    for (size_t i = 1; i < length; ++i) {
        bool ok = (text[i] >= 'a' && text[i] <= 'z') ||
                  (text[i] >= '0' && text[i] <= '9') || text[i] == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}
