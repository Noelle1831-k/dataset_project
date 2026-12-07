#include "common.h"
#include <errno.h>

static const char *const COMMANDS[] = {
    "INIT", "PLACE", "REMOVE", "ROLLBACK", "LEADERBOARD", "INSPECT", "EXIT", "QUIT"
};

static bool command_known(const char *command) {
    size_t index;
    for (index = 0; index < sizeof(COMMANDS) / sizeof(COMMANDS[0]); ++index) {
        if (strcmp(command, COMMANDS[index]) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_find(const ParsedLine *line, const char *key, const char **value) {
    int index;
    for (index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            if (value != NULL) {
                *value = line->values[index];
            }
            return NULL;
        }
    }
    return "ARG";
}

const char *lex_has(const ParsedLine *line, const char *key) {
    return lex_find(line, key, NULL);
}

const char *lex_parse_line(const char *line, ParsedLine *out) {
    const char *cursor = line;
    char token[VALUE_LEN];
    bool first = true;
    size_t length;
    memset(out, 0, sizeof(*out));
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(token)) {
                return "SYNTAX";
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        if (first) {
            size_t index;
            for (index = 0; token[index] != '\0'; ++index) {
                token[index] = (char)toupper((unsigned char)token[index]);
            }
            if (!command_known(token)) {
                return "CMD";
            }
            strncpy(out->command, token, sizeof(out->command) - 1);
            first = false;
            continue;
        }
        {
            char *equal = strchr(token, '=');
            size_t key_len;
            size_t value_len;
            int index;
            if (equal == NULL || equal == token || equal[1] == '\0') {
                return "SYNTAX";
            }
            *equal = '\0';
            key_len = strlen(token);
            value_len = strlen(equal + 1);
            if (key_len >= KEY_LEN || value_len >= VALUE_LEN || out->count >= MAX_FIELDS) {
                return "SYNTAX";
            }
            for (index = 0; index < out->count; ++index) {
                if (strcmp(out->keys[index], token) == 0) {
                    return "SYNTAX";
                }
            }
            strcpy(out->keys[out->count], token);
            strcpy(out->values[out->count], equal + 1);
            ++out->count;
        }
    }
    if (first) {
        return "SYNTAX";
    }
    return NULL;
}

const char *lex_decode_int(const ParsedLine *line, const char *key, bool required,
                           int64_t fallback, int64_t *out) {
    const char *raw = NULL;
    const char *error = lex_find(line, key, &raw);
    char *end = NULL;
    long long parsed;
    if (error != NULL) {
        if (!required) {
            *out = fallback;
            return NULL;
        }
        return "ARG";
    }
    if (raw[0] == '\0' || (raw[0] == '-' && raw[1] == '\0')) {
        return "TYPE";
    }
    {
        size_t index = raw[0] == '-' ? 1 : 0;
        for (; raw[index] != '\0'; ++index) {
            if (!isdigit((unsigned char)raw[index])) {
                return "TYPE";
            }
        }
    }
    errno = 0;
    parsed = strtoll(raw, &end, 10);
    if (errno == ERANGE) {
        return "RANGE";
    }
    if (end == raw || *end != '\0') {
        return "TYPE";
    }
    *out = (int64_t)parsed;
    return NULL;
}

const char *lex_allow_only(const ParsedLine *line, const char *const *allowed, int count) {
    int field;
    for (field = 0; field < line->count; ++field) {
        int index;
        bool known = false;
        for (index = 0; index < count; ++index) {
            if (strcmp(line->keys[field], allowed[index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "ARG";
        }
    }
    return NULL;
}

const char *lex_require_keys(const ParsedLine *line, const char *const *required, int count) {
    int index;
    for (index = 0; index < count; ++index) {
        if (lex_has(line, required[index]) != NULL) {
            return "ARG";
        }
    }
    return NULL;
}

const char *lex_in_range(int64_t value, int64_t low, int64_t high) {
    if (value < low || value > high) {
        return "RANGE";
    }
    return NULL;
}
