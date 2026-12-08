#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "RANGE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_COMPLETE: return "COMPLETE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_STATE: return "STATE";
        default: return "UNKNOWN";
    }
}

static bool valid_name(const char *text, size_t limit) {
    size_t length;
    size_t i;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            return false;
        }
    }
    return true;
}

static int find_pair(const LexLine *line, const char *key) {
    int i;
    for (i = 0; i < line->pair_count; ++i) {
        if (strcmp(line->keys[i], key) == 0) {
            return i;
        }
    }
    return -1;
}

bool lex_has(const LexLine *line, const char *key) {
    return find_pair(line, key) >= 0;
}

StatusCode lex_parse(const char *raw, LexLine *out) {
    char copy[MAX_LINE + 1];
    char *token;
    int used = 0;
    if (raw == NULL || strlen(raw) > MAX_LINE) {
        return ST_SYNTAX;
    }
    strcpy(copy, raw);
    memset(out, 0, sizeof(*out));
    token = strtok(copy, " \t\r\n");
    if (token == NULL || strlen(token) > MAX_TOKEN || !valid_name(token, MAX_TOKEN)) {
        return ST_SYNTAX;
    }
    strcpy(out->command, token);
    for (token = strtok(NULL, " \t\r\n"); token != NULL; token = strtok(NULL, " \t\r\n")) {
        char *eq;
        char *last;
        size_t i;
        if (used >= MAX_ARGS || strlen(token) > MAX_TOKEN) {
            return ST_SYNTAX;
        }
        eq = strchr(token, '=');
        last = strrchr(token, '=');
        if (eq == NULL || eq == token || eq != last) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        if (!valid_name(token, MAX_TOKEN) || eq[1] == '\0' || lex_has(out, token)) {
            return ST_SYNTAX;
        }
        strcpy(out->keys[used], token);
        for (i = 0; out->keys[used][i] != '\0'; ++i) {
            out->keys[used][i] = (char)tolower((unsigned char)out->keys[used][i]);
        }
        strcpy(out->values[used], eq + 1);
        out->pair_count = used + 1;
        used += 1;
    }
    out->pair_count = used;
    for (used = 0; out->command[used] != '\0'; ++used) {
        out->command[used] = (char)toupper((unsigned char)out->command[used]);
    }
    return ST_OK;
}

StatusCode lex_check_keys(const LexLine *line, const char *const *allowed, int allowed_count) {
    int i;
    int j;
    for (i = 0; i < line->pair_count; ++i) {
        bool found = false;
        for (j = 0; j < allowed_count; ++j) {
            if (strcmp(line->keys[i], allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_get_name(const LexLine *line, const char *key, bool required,
                        char *out, size_t capacity) {
    int index = find_pair(line, key);
    if (index < 0) {
        return required ? ST_SYNTAX : ST_OK;
    }
    if (!valid_name(line->values[index], MAX_NAME) || capacity <= MAX_NAME) {
        return ST_BAD_ARG;
    }
    strcpy(out, line->values[index]);
    return ST_OK;
}

StatusCode lex_get_int(const LexLine *line, const char *key, int64_t low, int64_t high,
                       bool required, int64_t *out) {
    int index = find_pair(line, key);
    const char *text;
    size_t start;
    size_t i;
    int64_t value;
    *out = 0;
    if (index < 0) {
        return required ? ST_SYNTAX : ST_OK;
    }
    text = line->values[index];
    start = text[0] == '-' ? 1 : 0;
    if (start >= strlen(text) || strlen(text) > 18) {
        return ST_BAD_ARG;
    }
    for (i = start; text[i] != '\0'; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return ST_BAD_ARG;
        }
    }
    value = strtoll(text, NULL, 10);
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_get_choice(const LexLine *line, const char *key,
                          const char *const *choices, bool required,
                          char *out, size_t capacity) {
    int index = find_pair(line, key);
    int i;
    char upper[MAX_TOKEN];
    if (index < 0) {
        out[0] = '\0';
        return required ? ST_SYNTAX : ST_OK;
    }
    if (strlen(line->values[index]) >= MAX_TOKEN) {
        return ST_BAD_ARG;
    }
    strcpy(upper, line->values[index]);
    for (i = 0; upper[i] != '\0'; ++i) {
        upper[i] = (char)toupper((unsigned char)upper[i]);
    }
    for (i = 0; choices[i] != NULL; ++i) {
        char candidate[MAX_TOKEN];
        size_t j;
        if (strlen(choices[i]) >= MAX_TOKEN) {
            continue;
        }
        strcpy(candidate, choices[i]);
        for (j = 0; candidate[j] != '\0'; ++j) {
            candidate[j] = (char)toupper((unsigned char)candidate[j]);
        }
        if (strcmp(candidate, upper) == 0) {
            if (strlen(choices[i]) >= capacity) {
                return ST_BAD_ARG;
            }
            strcpy(out, choices[i]);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
