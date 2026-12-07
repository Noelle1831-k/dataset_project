#include "common.h"

const char *st_error(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_INSUFFICIENT: return "INSUFFICIENT";
        case ST_LIMIT: return "LIMIT";
        case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
        default: return "SYNTAX";
    }
}

void result_ok(Result *result) {
    result->status = ST_OK;
    result->count = 0;
}

void result_fail(Result *result, StatusCode status) {
    result->status = status;
    result->count = 0;
}

void result_add(Result *result, const char *line) {
    if (result->count >= 64) return;
    snprintf(result->lines[result->count], sizeof(result->lines[0]), "%s", line);
    result->count += 1;
}

bool lex_valid_atom(const char *text, size_t limit) {
    size_t length = strlen(text);
    if (length == 0 || length > limit) return false;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

StatusCode lex_parse_uint(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') return ST_SYNTAX;
    int64_t parsed = 0;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)text[i];
        if (!isdigit(ch)) return ST_SYNTAX;
        parsed = parsed * 10 + (int64_t)(ch - '0');
        if (parsed > 2000000000LL) return ST_BAD_ARG;
    }
    *value = parsed;
    return ST_OK;
}

static bool copy_atom(char *target, size_t size, const char *source, size_t limit) {
    size_t length = strlen(source);
    if (!lex_valid_atom(source, limit) || length >= size) return false;
    memcpy(target, source, length + 1);
    return true;
}

StatusCode lex_tokenize(const char *line, Command *command) {
    char buffer[8192];
    snprintf(buffer, sizeof(buffer), "%s", line);
    command->pcount = 0;
    command->verb[0] = '\0';
    char *cursor = buffer;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
    if (*cursor == '\0') return ST_EMPTY;
    char *end = cursor + strlen(cursor);
    while (end > cursor && isspace((unsigned char)end[-1])) end -= 1;
    *end = '\0';
    char *space = cursor;
    while (*space != '\0' && !isspace((unsigned char)*space)) space += 1;
    bool had_separator = *space != '\0';
    if (had_separator) *space = '\0';
    if (copy_atom(command->verb, sizeof(command->verb), cursor, 16)) {
        for (size_t i = 0; command->verb[i] != '\0'; ++i) {
            if (islower((unsigned char)command->verb[i])) return ST_SYNTAX;
        }
    } else {
        return ST_SYNTAX;
    }
    cursor = had_separator ? space + 1 : space;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        space = cursor;
        while (*space != '\0' && !isspace((unsigned char)*space)) space += 1;
        char *next = space;
        if (*space != '\0') {
            *space = '\0';
            next = space + 1;
        }
        char *eq = strchr(cursor, '=');
        if (eq == NULL || eq == cursor || strchr(eq + 1, '=') != NULL) return ST_SYNTAX;
        *eq = '\0';
        const char *key = cursor;
        const char *value = eq + 1;
        if (!lex_valid_atom(key, 16) || !lex_valid_atom(value, 32) ||
            command->pcount >= MAX_PARAMS) return ST_SYNTAX;
        for (int i = 0; i < command->pcount; ++i) {
            if (strcmp(command->params[i].key, key) == 0) return ST_SYNTAX;
        }
        if (!copy_atom(command->params[command->pcount].key,
                       sizeof(command->params[0].key), key, 16) ||
            !copy_atom(command->params[command->pcount].value,
                       sizeof(command->params[0].value), value, 32)) return ST_SYNTAX;
        command->pcount += 1;
        cursor = next;
    }
    return ST_OK;
}

const char *lex_get(const Command *command, const char *key) {
    for (int i = 0; i < command->pcount; ++i) {
        if (strcmp(command->params[i].key, key) == 0) return command->params[i].value;
    }
    return NULL;
}

StatusCode lex_check_keys(const Command *command, const char *const required[], int nreq,
                          const char *const optional[], int nopt) {
    for (int i = 0; i < nreq; ++i) {
        if (lex_get(command, required[i]) == NULL) return ST_SYNTAX;
    }
    for (int i = 0; i < command->pcount; ++i) {
        bool allowed = false;
        for (int j = 0; j < nreq; ++j) {
            if (strcmp(command->params[i].key, required[j]) == 0) allowed = true;
        }
        for (int j = 0; j < nopt; ++j) {
            if (strcmp(command->params[i].key, optional[j]) == 0) allowed = true;
        }
        if (!allowed) return ST_SYNTAX;
    }
    return ST_OK;
}
