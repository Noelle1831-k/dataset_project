#include "common.h"

void lex_split(char *text, char **tokens, int max_tokens, int *count) {
    int used = 0;
    char *cursor = text;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (used >= max_tokens) {
            break;
        }
        tokens[used] = cursor;
        ++used;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
    }
    *count = used;
}

bool lex_decode_int(const char *raw, int64_t *out) {
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    bool negative = raw[0] == '-';
    const char *digits = raw + (negative ? 1 : 0);
    size_t length = strlen(digits);
    if (length == 0 || length > 11) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = 0; i < length; ++i) {
        char ch = digits[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_valid_id(const char *raw) {
    if (raw == NULL) {
        return false;
    }
    size_t length = strlen(raw);
    if (length < 1 || length > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = raw[i];
        bool digit = ch >= '0' && ch <= '9';
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !letter && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_is_role(const char *role) {
    if (role == NULL) {
        return false;
    }
    return strcmp(role, "TANK") == 0 || strcmp(role, "HEALER") == 0 ||
           strcmp(role, "DPS") == 0 || strcmp(role, "SUPPORT") == 0;
}

void lex_parse_line(char *text, ParsedLine *line) {
    char *tokens[MAX_TOKENS];
    int count = 0;
    memset(line, 0, sizeof(*line));
    lex_split(text, tokens, MAX_TOKENS, &count);
    if (count == 0) {
        return;
    }
    line->cmd = tokens[0];
    if (strchr(line->cmd, '=') != NULL) {
        line->cmd = NULL;
        snprintf(line->error, sizeof(line->error), "ERR SYNTAX bare command expected");
        return;
    }
    for (int i = 1; i < count; ++i) {
        char *token = tokens[i];
        char *eq = strchr(token, '=');
        if (eq == NULL) {
            snprintf(line->error, sizeof(line->error), "ERR SYNTAX arg=%s", token);
            return;
        }
        *eq = '\0';
        char *key = token;
        char *value = eq + 1;
        if (key[0] == '\0' || value[0] == '\0') {
            snprintf(line->error, sizeof(line->error), "ERR SYNTAX arg=%s=%s", key, value);
            return;
        }
        for (int j = 0; j < line->arg_count; ++j) {
            if (strcmp(line->args[j].key, key) == 0) {
                snprintf(line->error, sizeof(line->error), "ERR SYNTAX dup_key=%s", key);
                return;
            }
        }
        if (line->arg_count >= MAX_ARGS) {
            snprintf(line->error, sizeof(line->error), "ERR SYNTAX arg=%s", key);
            return;
        }
        line->args[line->arg_count].key = key;
        line->args[line->arg_count].value = value;
        line->arg_count += 1;
    }
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->arg_count; ++i) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

bool lex_check_keys(const ParsedLine *line, const char *const *allowed, int allowed_count, const char **extra) {
    for (int i = 0; i < line->arg_count; ++i) {
        bool matched = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(line->args[i].key, allowed[j]) == 0) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            *extra = line->args[i].key;
            return false;
        }
    }
    return true;
}

bool lex_int_arg(const ParsedLine *line, const char *key, int64_t *out) {
    const char *raw = lex_arg(line, key);
    if (raw == NULL) {
        return false;
    }
    return lex_decode_int(raw, out);
}

bool lex_role_arg(const ParsedLine *line, char *role, size_t cap) {
    const char *raw = lex_arg(line, "role");
    if (raw == NULL || !lex_is_role(raw)) {
        return false;
    }
    snprintf(role, cap, "%s", raw);
    return true;
}
