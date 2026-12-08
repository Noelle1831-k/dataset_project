#include "common.h"

static void lex_upper(char *text) {
    while (*text != '\0') {
        *text = (char)toupper((unsigned char)*text);
        text += 1;
    }
}

static int lex_next_token(const char *line, size_t *cursor, char token[MAX_TOKEN]) {
    size_t index = *cursor;
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
        index += 1;
    }
    if (line[index] == '\0') {
        *cursor = index;
        return 0;
    }
    size_t length = 0;
    while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
        if (length + 1 >= MAX_TOKEN) {
            return -1;
        }
        token[length] = line[index];
        length += 1;
        index += 1;
    }
    token[length] = '\0';
    *cursor = index;
    return 1;
}

StatusCode lex_command(const char *line, char command[32]) {
    char token[MAX_TOKEN];
    size_t cursor = 0;
    int found = lex_next_token(line, &cursor, token);
    if (found < 0 || strlen(token) >= 32) {
        return ST_BAD_ARG;
    }
    if (found == 0) {
        command[0] = '\0';
        return ST_OK;
    }
    strcpy(command, token);
    lex_upper(command);
    return ST_OK;
}

StatusCode lex_pairs(const char *line, PairList *pairs) {
    char token[MAX_TOKEN];
    size_t cursor = 0;
    pairs->count = 0;
    (void)lex_next_token(line, &cursor, token);
    while (true) {
        int found = lex_next_token(line, &cursor, token);
        if (found < 0) {
            return ST_SYNTAX;
        }
        if (found == 0) {
            return ST_OK;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (pairs->count >= MAX_PAIRS || strlen(token) >= 32 || strlen(equals + 1) >= 64) {
            return ST_BAD_ARG;
        }
        for (int index = 0; index < pairs->count; index += 1) {
            if (strcmp(pairs->items[index].key, token) == 0) {
                return ST_SYNTAX;
            }
        }
        strcpy(pairs->items[pairs->count].key, token);
        strcpy(pairs->items[pairs->count].value, equals + 1);
        pairs->count += 1;
    }
}

const char *lex_find(const PairList *pairs, const char *key) {
    for (int index = 0; index < pairs->count; index += 1) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_int(const char *raw, int64_t *value, int64_t low, int64_t high) {
    if (raw == NULL || *raw == '\0') {
        return ST_BAD_VALUE;
    }
    int sign = 1;
    const char *cursor = raw;
    if (*cursor == '+' || *cursor == '-') {
        sign = (*cursor == '-') ? -1 : 1;
        cursor += 1;
    }
    if (*cursor == '\0') {
        return ST_BAD_VALUE;
    }
    int64_t total = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_VALUE;
        }
        total = total * 10 + (*cursor - '0');
        if (total > 1000000000LL) {
            return ST_BAD_VALUE;
        }
        cursor += 1;
    }
    total *= sign;
    if (total < low || total > high) {
        return ST_BAD_VALUE;
    }
    *value = total;
    return ST_OK;
}

StatusCode lex_require(const PairList *pairs, const char *allowed[], int nallowed,
                       const char *required[], int nrequired) {
    for (int index = 0; index < pairs->count; index += 1) {
        bool permitted = false;
        for (int check = 0; check < nallowed; check += 1) {
            if (strcmp(pairs->items[index].key, allowed[check]) == 0) {
                permitted = true;
            }
        }
        if (!permitted) {
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < nrequired; index += 1) {
        if (lex_find(pairs, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_BAD_VALUE: return "BAD_VALUE";
    case ST_SYNTAX: return "SYNTAX";
    case ST_EXISTS: return "EXISTS";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_NO_REV: return "NO_REV";
    case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
    case ST_LIMIT: return "LIMIT";
    default: return "OK";
    }
}
