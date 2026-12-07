#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_UNKNOWN: return "UNKNOWN_CMD";
    case ST_ARG: return "ARG";
    case ST_TYPE: return "TYPE";
    case ST_DOMAIN: return "DOMAIN";
    case ST_CONFLICT: return "CONFLICT";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_ROLLBACK_DEPTH: return "ROLLBACK_DEPTH";
    }
    return "ARG";
}

int lex_tokenize(const char *line, char tokens[][SCHED_MAX_TOKEN], int capacity) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (count < capacity) {
            size_t length = (size_t)(cursor - start);
            if (length >= SCHED_MAX_TOKEN) {
                length = SCHED_MAX_TOKEN - 1;
            }
            memcpy(tokens[count], start, length);
            tokens[count][length] = '\0';
        }
        count++;
    }
    return count;
}

StatusCode lex_parse_args(char tokens[][SCHED_MAX_TOKEN], int start, int count, Args *args) {
    int index;
    args->count = 0;
    if (start >= count) {
        return ST_OK;
    }
    for (index = start; index < count; ++index) {
        char *split = strchr(tokens[index], '=');
        size_t key_length;
        size_t value_length;
        int prior;
        if (split == NULL) {
            return ST_SYNTAX;
        }
        key_length = (size_t)(split - tokens[index]);
        value_length = strlen(split + 1);
        if (key_length == 0 || value_length == 0 ||
            key_length >= SCHED_NAME || value_length >= SCHED_MAX_TOKEN ||
            args->count >= SCHED_MAX_ARGS) {
            return ST_ARG;
        }
        for (prior = 0; prior < args->count; ++prior) {
            if (strncmp(args->keys[prior], tokens[index], key_length) == 0 &&
                args->keys[prior][key_length] == '\0') {
                return ST_ARG;
            }
        }
        memcpy(args->keys[args->count], tokens[index], key_length);
        args->keys[args->count][key_length] = '\0';
        memcpy(args->values[args->count], split + 1, value_length);
        args->values[args->count][value_length] = '\0';
        args->count++;
    }
    return ST_OK;
}

const char *args_get(const Args *args, const char *key) {
    int index;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}

bool args_has(const Args *args, const char *key) {
    return args_get(args, key) != NULL;
}

StatusCode lex_require(const Args *args, const char *const *allowed, int allowed_count,
                       const char *const *required, int required_count) {
    int index;
    int check;
    for (index = 0; index < args->count; ++index) {
        bool known = false;
        for (check = 0; check < allowed_count; ++check) {
            if (strcmp(args->keys[index], allowed[check]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_ARG;
        }
    }
    for (check = 0; check < required_count; ++check) {
        if (!args_has(args, required[check])) {
            return ST_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_int(const Args *args, const char *key, bool required,
                          int64_t *value, bool *present) {
    const char *text = args_get(args, key);
    size_t index = 0;
    char *end = NULL;
    long long parsed;
    if (text == NULL) {
        if (present != NULL) {
            *present = false;
        }
        return required ? ST_ARG : ST_OK;
    }
    if (present != NULL) {
        *present = true;
    }
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_TYPE;
    }
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return ST_TYPE;
        }
        index++;
    }
    errno = 0;
    parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_DOMAIN;
    }
    *value = (int64_t)parsed;
    return ST_OK;
}

bool lex_name_ok(const char *value) {
    size_t index;
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    if (length == 0 || length >= SCHED_NAME) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)value[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
