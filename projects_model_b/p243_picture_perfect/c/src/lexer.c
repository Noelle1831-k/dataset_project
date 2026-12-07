#include "common.h"

static bool copy_lower(char *dst, size_t cap, const char *src, size_t length) {
    if (length == 0 || length >= cap) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[length] = '\0';
    return true;
}

static bool copy_upper(char *dst, size_t cap, const char *src, size_t length) {
    if (length == 0 || length >= cap) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        dst[i] = (char)toupper((unsigned char)src[i]);
    }
    dst[length] = '\0';
    return true;
}

bool lex_tokenize(const char *line, Command *out) {
    out->argc = 0;
    out->name[0] = '\0';
    const char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return false;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (!copy_upper(out->name, ARG_KEY_MAX, start, (size_t)(cursor - start))) {
        return false;
    }
    while (true) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        const char *equals = memchr(start, '=', (size_t)(cursor - start));
        if (equals == NULL || out->argc >= MAX_ARGS) {
            return false;
        }
        if (!copy_lower(out->args[out->argc].key, ARG_KEY_MAX, start, (size_t)(equals - start))) {
            return false;
        }
        const size_t value_len = (size_t)(cursor - equals - 1);
        if (value_len >= ARG_VALUE_MAX) {
            return false;
        }
        memcpy(out->args[out->argc].value, equals + 1, value_len);
        out->args[out->argc].value[value_len] = '\0';
        for (int prior = 0; prior < out->argc; ++prior) {
            if (strcmp(out->args[prior].key, out->args[out->argc].key) == 0) {
                return false;
            }
        }
        out->argc += 1;
    }
    return true;
}

const char *lex_get(const Command *cmd, const char *key) {
    for (int i = 0; i < cmd->argc; ++i) {
        if (strcmp(cmd->args[i].key, key) == 0) {
            return cmd->args[i].value;
        }
    }
    return NULL;
}

bool lex_has(const Command *cmd, const char *key) {
    return lex_get(cmd, key) != NULL;
}

bool lex_parse_i64(const char *text, int64_t lo, int64_t hi, int64_t *out) {
    if (text == NULL) {
        return false;
    }
    const char *body = text[0] == '-' ? text + 1 : text;
    const size_t length = strlen(body);
    if (length == 0 || length > 9) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = 0; i < length; ++i) {
        if (body[i] < '0' || body[i] > '9') {
            return false;
        }
        value = value * 10 + (body[i] - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = value;
    return true;
}

StatusCode lex_arg_int(const Command *cmd, const char *key, int64_t lo, int64_t hi, int64_t *out) {
    const char *text = lex_get(cmd, key);
    if (text == NULL) {
        return ST_MISSING_ARG;
    }
    return lex_parse_i64(text, lo, hi, out) ? ST_OK : ST_BAD_ARG;
}

StatusCode lex_arg_int_default(const Command *cmd, const char *key, int64_t lo, int64_t hi,
                               int64_t fallback, int64_t *out) {
    const char *text = lex_get(cmd, key);
    if (text == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_parse_i64(text, lo, hi, out) ? ST_OK : ST_BAD_ARG;
}

static bool equals_ci(const char *left, const char *right) {
    if (strlen(left) != strlen(right)) {
        return false;
    }
    for (size_t i = 0; left[i] != '\0'; ++i) {
        if (tolower((unsigned char)left[i]) != tolower((unsigned char)right[i])) {
            return false;
        }
    }
    return true;
}

StatusCode lex_arg_choice(const Command *cmd, const char *key, const char **allowed, int count,
                          const char **out) {
    const char *text = lex_get(cmd, key);
    if (text == NULL) {
        return ST_MISSING_ARG;
    }
    for (int i = 0; i < count; ++i) {
        if (equals_ci(text, allowed[i])) {
            *out = allowed[i];
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_arg_choice_default(const Command *cmd, const char *key, const char **allowed, int count,
                                  const char *fallback, const char **out) {
    if (!lex_has(cmd, key)) {
        *out = fallback;
        return ST_OK;
    }
    return lex_arg_choice(cmd, key, allowed, count, out);
}

StatusCode lex_arg_edges(const Command *cmd, const char *key, int64_t edges[4]) {
    const char *text = lex_get(cmd, key);
    if (text == NULL) {
        return ST_MISSING_ARG;
    }
    const size_t length = strlen(text);
    int field = 0;
    size_t start = 0;
    for (size_t i = 0; i <= length; ++i) {
        if (i == length || text[i] == ',') {
            if (field >= 4 || i == start) {
                return ST_BAD_ARG;
            }
            char part[16];
            const size_t part_len = i - start;
            if (part_len >= sizeof(part)) {
                return ST_BAD_ARG;
            }
            memcpy(part, text + start, part_len);
            part[part_len] = '\0';
            if (!lex_parse_i64(part, 0, 9, &edges[field])) {
                return ST_BAD_ARG;
            }
            field += 1;
            start = i + 1;
        }
    }
    return field == 4 ? ST_OK : ST_BAD_ARG;
}

bool lex_stray_key(const Command *cmd, const char **allowed, int count) {
    for (int i = 0; i < cmd->argc; ++i) {
        bool seen = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(cmd->args[i].key, allowed[j]) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            return true;
        }
    }
    return false;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_MISSING_ARG: return "MISSING_ARG";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_DUPLICATE_ID: return "DUPLICATE_ID";
        case ST_SLOT_TAKEN: return "SLOT_TAKEN";
        case ST_UNKNOWN_ID: return "UNKNOWN_ID";
        case ST_ALREADY_PLACED: return "ALREADY_PLACED";
        case ST_NOT_PLACED: return "NOT_PLACED";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_ARG_RANGE: return "ARG_RANGE";
        case ST_OK: break;
    }
    return "BAD_ARG";
}
