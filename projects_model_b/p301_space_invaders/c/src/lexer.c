#include "common.h"

static int split_tokens(char *line, char **tokens, int limit) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < limit) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

static void uppercase(char *text) {
    for (; *text != '\0'; text++) {
        *text = (char)toupper((unsigned char)*text);
    }
}

static bool same_key(const Request *request, const char *key, int *index) {
    for (int i = 0; i < request->count; i++) {
        if (strcmp(request->keys[i], key) == 0) {
            if (index != NULL) *index = i;
            return true;
        }
    }
    return false;
}

StatusCode lex_decode(const char *line, Request *request) {
    char work[1024];
    char *tokens[32];
    size_t length = strlen(line);
    if (length >= sizeof(work)) return ST_SYNTAX;
    memcpy(work, line, length + 1);
    request->count = 0;
    int total = split_tokens(work, tokens, 32);
    if (total == 0) return ST_EMPTY;
    size_t command_len = strlen(tokens[0]);
    if (command_len >= MAX_TEXT) return ST_SYNTAX;
    strcpy(request->command, tokens[0]);
    uppercase(request->command);
    if (strcmp(request->command, "EXIT") == 0 ||
        strcmp(request->command, "QUIT") == 0) {
        return total == 1 ? ST_OK : ST_SYNTAX;
    }
    if (strcmp(request->command, "INIT") != 0 &&
        strcmp(request->command, "SPAWN") != 0 &&
        strcmp(request->command, "MOVE") != 0 &&
        strcmp(request->command, "FIRE") != 0 &&
        strcmp(request->command, "STEP") != 0 &&
        strcmp(request->command, "ROLLBACK") != 0 &&
        strcmp(request->command, "REPORT") != 0) {
        return ST_CMD;
    }
    for (int index = 1; index < total; index++) {
        if (request->count >= MAX_ARGS) return ST_SYNTAX;
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || equals == tokens[index] || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = tokens[index];
        const char *value = equals + 1;
        if (strlen(key) >= MAX_TEXT || strlen(value) >= MAX_TEXT) return ST_SYNTAX;
        for (int old = 0; old < request->count; old++) {
            if (strcmp(request->keys[old], key) == 0) return ST_SYNTAX;
        }
        strcpy(request->keys[request->count], key);
        strcpy(request->values[request->count], value);
        request->count++;
    }
    return ST_OK;
}

StatusCode lex_int(const Request *request, const char *key,
                   int64_t low, int64_t high, int64_t *value) {
    int index = 0;
    if (!same_key(request, key, &index)) return ST_BAD_ARG;
    const char *text = request->values[index];
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') return ST_BAD_ARG;
    int64_t parsed = 0;
    for (; *cursor != '\0'; cursor++) {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_ARG;
        int digit = *cursor - '0';
        if (parsed > (INT64_MAX - digit) / 10) return ST_BAD_ARG;
        parsed = parsed * 10 + digit;
    }
    if (negative) parsed = -parsed;
    if (parsed < low || parsed > high) return ST_RANGE;
    *value = parsed;
    return ST_OK;
}

StatusCode lex_text(const Request *request, const char *key,
                    const char *const *allowed, int count, char *out) {
    int index = 0;
    if (!same_key(request, key, &index)) return ST_BAD_ARG;
    if (strlen(request->values[index]) >= MAX_TEXT) return ST_BAD_ARG;
    strcpy(out, request->values[index]);
    uppercase(out);
    for (int i = 0; i < count; i++) {
        if (strcmp(out, allowed[i]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode lex_ensure(const Request *request, const char *const *allowed, int count) {
    for (int index = 0; index < request->count; index++) {
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (strcmp(request->keys[index], allowed[i]) == 0) found = true;
        }
        if (!found) return ST_SYNTAX;
    }
    return ST_OK;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_CMD: return "CMD";
        case ST_RANGE: return "RANGE";
        case ST_STATE: return "STATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DEAD: return "DEAD";
        case ST_LIMIT: return "LIMIT";
        case ST_BOUNDS: return "BOUNDS";
        case ST_EMPTY: return "EMPTY";
    }
    return "ARG";
}
