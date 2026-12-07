#include "common.h"

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static char lex_upper(char ch) {
    return (ch >= 'a' && ch <= 'z') ? (char)(ch - 32) : ch;
}

static char lex_lower(char ch) {
    return (ch >= 'A' && ch <= 'Z') ? (char)(ch + 32) : ch;
}

static bool lex_id_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

int lex_parse(const char *line, LexLine *out) {
    char buffer[LEX_LINE_BUF];
    char *tokens[LEX_MAX_TOKENS + 1];
    size_t n_tokens = 0;
    size_t length;
    size_t index = 0;

    memset(out, 0, sizeof(*out));
    length = strlen(line);
    if (length >= sizeof(buffer)) {
        length = sizeof(buffer) - 1;
    }
    memcpy(buffer, line, length);
    buffer[length] = '\0';
    while (index < length) {
        while (index < length && lex_is_space(buffer[index])) {
            buffer[index] = '\0';
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (n_tokens >= LEX_MAX_TOKENS + 1) {
            return -1;
        }
        tokens[n_tokens] = &buffer[index];
        n_tokens += 1;
        while (index < length && !lex_is_space(buffer[index])) {
            index += 1;
        }
    }
    if (n_tokens == 0) {
        return 0;
    }
    if (strlen(tokens[0]) >= LEX_CMD_BUF) {
        return -1;
    }
    for (index = 0; tokens[0][index] != '\0'; index += 1) {
        out->command[index] = lex_upper(tokens[0][index]);
    }
    out->command[index] = '\0';
    for (size_t slot = 1; slot < n_tokens; slot += 1) {
        char *token = tokens[slot];
        char *eq = strchr(token, '=');
        size_t key_len;
        size_t val_len;
        if (eq == NULL || out->count >= LEX_MAX_TOKENS) {
            return -1;
        }
        key_len = (size_t)(eq - token);
        if (key_len == 0 || key_len >= LEX_KEY_BUF) {
            return -1;
        }
        for (index = 0; index < key_len; index += 1) {
            out->keys[out->count][index] = lex_lower(token[index]);
        }
        out->keys[out->count][key_len] = '\0';
        val_len = strlen(eq + 1);
        if (val_len >= LEX_VAL_BUF) {
            return -1;
        }
        memcpy(out->vals[out->count], eq + 1, val_len + 1);
        for (size_t prior = 0; prior < out->count; prior += 1) {
            if (strcmp(out->keys[prior], out->keys[out->count]) == 0) {
                return -1;
            }
        }
        out->count += 1;
    }
    return 1;
}

const char *lex_get(const LexLine *line, const char *key) {
    for (size_t index = 0; index < line->count; index += 1) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->vals[index];
        }
    }
    return NULL;
}

bool lex_keys_ok(const LexLine *line, const char *const *allowed, size_t allowed_count,
                 const char *const *required, size_t required_count) {
    for (size_t need = 0; need < required_count; need += 1) {
        if (lex_get(line, required[need]) == NULL) {
            return false;
        }
    }
    for (size_t slot = 0; slot < line->count; slot += 1) {
        bool known = false;
        for (size_t permit = 0; permit < allowed_count; permit += 1) {
            if (strcmp(line->keys[slot], allowed[permit]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool lex_decode_id(const char *raw, size_t limit, char out[LEX_VAL_BUF]) {
    size_t length;
    if (raw == NULL) {
        return false;
    }
    length = strlen(raw);
    if (length < 1 || length > limit) {
        return false;
    }
    if (raw[0] < 'A' || raw[0] > 'Z') {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!lex_id_char(raw[index])) {
            return false;
        }
    }
    snprintf(out, LEX_VAL_BUF, "%s", raw);
    return true;
}

bool lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    size_t length;
    if (raw == NULL) {
        return false;
    }
    length = strlen(raw);
    if (length < 1 || length > 9) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(raw[index] - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_enum(const char *raw, const char *const *allowed, size_t allowed_count,
                     char out[DOM_SPORT_BUF]) {
    char upper[LEX_VAL_BUF];
    size_t length;
    if (raw == NULL) {
        return false;
    }
    length = strlen(raw);
    if (length < 1 || length >= DOM_SPORT_BUF) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        upper[index] = lex_upper(raw[index]);
    }
    upper[length] = '\0';
    for (size_t slot = 0; slot < allowed_count; slot += 1) {
        if (strcmp(allowed[slot], upper) == 0) {
            snprintf(out, DOM_SPORT_BUF, "%s", upper);
            return true;
        }
    }
    return false;
}
