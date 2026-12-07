#include "common.h"

const char *status_text(StatusCode status) {
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_ARG: return "ARG";
    case ST_RANGE: return "RANGE";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_OVERLOAD: return "OVERLOAD";
    case ST_EMPTY: return "EMPTY";
    default: return "OK";
    }
}

void out_reset(OutBuf *out) {
    out->count = 0;
}

void out_add(OutBuf *out, const char *format, ...) {
    if (out->count >= OUT_MAX) return;
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_WIDTH, format, args);
    va_end(args);
    out->count += 1;
}

const char *lex_get(const Args *args, const char *key) {
    int index;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) return args->items[index].value;
    }
    return NULL;
}

bool lex_has(const Args *args, const char *key) {
    return lex_get(args, key) != NULL;
}

StatusCode lex_reject_extra(const Args *args, const char *const *allowed, int count) {
    int index;
    int slot;
    for (index = 0; index < args->count; ++index) {
        bool found = false;
        for (slot = 0; slot < count; ++slot) {
            if (strcmp(args->items[index].key, allowed[slot]) == 0) found = true;
        }
        if (!found) return ST_SYNTAX;
    }
    return ST_OK;
}

static char *skip_space(char *cursor) {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
    return cursor;
}

StatusCode lex_parse_line(const char *line, char *command, Args *args) {
    char work[768];
    char *cursor;
    char *part;
    size_t length = strlen(line);
    if (length >= sizeof(work)) return ST_SYNTAX;
    memcpy(work, line, length + 1);
    cursor = skip_space(work);
    if (*cursor == '\0') return ST_SYNTAX;
    part = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
    if (*cursor != '\0') {
        *cursor = '\0';
        cursor += 1;
    }
    if (strlen(part) >= 32) return ST_SYNTAX;
    for (size_t i = 0; part[i] != '\0'; ++i) command[i] = (char)toupper((unsigned char)part[i]);
    command[strlen(part)] = '\0';
    args->count = 0;
    while (true) {
        char *equals;
        char *value;
        int existing;
        cursor = skip_space(cursor);
        if (*cursor == '\0') break;
        part = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        if (args->count >= MAX_ARGS) return ST_SYNTAX;
        equals = strchr(part, '=');
        if (equals == NULL || equals == part || equals[1] == '\0') return ST_SYNTAX;
        value = equals + 1;
        if ((size_t)(equals - part) >= sizeof(args->items[0].key)) return ST_SYNTAX;
        if (strlen(value) >= sizeof(args->items[0].value)) return ST_SYNTAX;
        for (char *p = part; p < equals; ++p) *p = (char)tolower((unsigned char)*p);
        for (existing = 0; existing < args->count; ++existing) {
            if (strncmp(args->items[existing].key, part, (size_t)(equals - part)) == 0 &&
                args->items[existing].key[equals - part] == '\0') return ST_SYNTAX;
        }
        *equals = '\0';
        memcpy(args->items[args->count].key, part, (size_t)(equals - part) + 1);
        memcpy(args->items[args->count].value, value, strlen(value) + 1);
        args->count += 1;
    }
    return args->count >= 0 ? ST_OK : ST_SYNTAX;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *value) {
    const char *digits = raw;
    char *end = NULL;
    int64_t parsed;
    if (raw == NULL || *raw == '\0') return ST_ARG;
    if (*digits == '+' || *digits == '-') digits += 1;
    if (*digits == '\0') return ST_ARG;
    for (const char *p = digits; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) return ST_ARG;
    }
    errno = 0;
    parsed = strtoll(raw, &end, 10);
    if (errno != 0 || end == raw || *end != '\0') return ST_ARG;
    if (parsed < low) return ST_RANGE;
    if (parsed > high) return ST_RANGE;
    *value = parsed;
    return ST_OK;
}

StatusCode lex_id(const char *raw, char *value) {
    size_t length;
    if (raw == NULL) return ST_ARG;
    length = strlen(raw);
    if (length < 1 || length > 31 || raw[0] == '-') return ST_ARG;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)raw[i];
        if (!isalnum(ch) && ch != '-' && ch != '_') return ST_ARG;
    }
    memcpy(value, raw, length + 1);
    return ST_OK;
}

StatusCode lex_name(const char *raw, char *value) {
    size_t length;
    if (raw == NULL) return ST_ARG;
    length = strlen(raw);
    if (length < 1 || length > 40) return ST_ARG;
    for (size_t i = 0; i < length; ++i) {
        if (isspace((unsigned char)raw[i])) return ST_ARG;
    }
    memcpy(value, raw, length + 1);
    return ST_OK;
}

StatusCode lex_status(const char *raw, int *value) {
    char upper[8];
    size_t length;
    if (raw == NULL) return ST_ARG;
    length = strlen(raw);
    if (length >= sizeof(upper)) return ST_ARG;
    for (size_t i = 0; i < length; ++i) upper[i] = (char)toupper((unsigned char)raw[i]);
    upper[length] = '\0';
    if (strcmp(upper, "OPEN") == 0) {
        *value = 0;
        return ST_OK;
    }
    if (strcmp(upper, "DONE") == 0) {
        *value = 1;
        return ST_OK;
    }
    return ST_ARG;
}
