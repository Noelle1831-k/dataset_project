#include "common.h"

static const char *const COMMANDS[] = {
    "INIT", "REGISTER", "ACT", "ZONE", "ROLLBACK", "QUERY", "EXIT", "QUIT", NULL
};

const char *st_text(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOTFOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_SYNTAX: return "SYNTAX";
    case ST_STATE: return "STATE";
    case ST_DUP: return "DUP";
    case ST_DEAD: return "DEAD";
    case ST_TEAM: return "TEAM";
    case ST_RANGE: return "RANGE";
    case ST_FULL: return "FULL";
    case ST_ZONE: return "ZONE";
    default: return "ARG";
    }
}

void out_reset(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *format, ...) {
    if (out->count >= OUT_MAX) return;
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_WIDTH, format, args);
    va_end(args);
    out->count += 1;
}

static bool valid_command(const char *name) {
    int index;
    if (name[0] == '\0' || !isupper((unsigned char)name[0])) return false;
    for (index = 0; name[index] != '\0'; ++index) {
        unsigned char ch = (unsigned char)name[index];
        if (!(isupper(ch) || isdigit(ch) || name[index] == '_')) return false;
    }
    for (index = 0; COMMANDS[index] != NULL; ++index) {
        if (strcmp(name, COMMANDS[index]) == 0) return true;
    }
    return false;
}

static bool valid_key(const char *key) {
    int index;
    if (key[0] == '\0' || !islower((unsigned char)key[0])) return false;
    for (index = 0; key[index] != '\0'; ++index) {
        unsigned char ch = (unsigned char)key[index];
        if (!(islower(ch) || isdigit(ch) || key[index] == '_')) return false;
    }
    return true;
}

StatusCode lex_parse(const char *raw, Command *command) {
    const char *cursor = raw;
    char token[MAX_TOKEN];
    size_t length;
    memset(command, 0, sizeof(*command));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
    if (*cursor == '\0') {
        command->blank = true;
        return ST_OK;
    }
    length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= sizeof(token)) return ST_SYNTAX;
        token[length++] = (char)toupper((unsigned char)*cursor);
        cursor += 1;
    }
    token[length] = '\0';
    if (!valid_command(token)) return ST_SYNTAX;
    strncpy(command->name, token, sizeof(command->name) - 1);
    while (*cursor != '\0') {
        const char *start;
        const char *equals;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
        if ((size_t)(cursor - start) >= sizeof(token) || command->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        memcpy(token, start, (size_t)(cursor - start));
        token[cursor - start] = '\0';
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *((char *)equals) = '\0';
        if (!valid_key(token) || strlen(equals + 1) >= MAX_VALUE) return ST_SYNTAX;
        int prior;
        for (prior = 0; prior < command->argc; ++prior) {
            if (strcmp(command->args[prior].key, token) == 0) return ST_SYNTAX;
        }
        strncpy(command->args[command->argc].key, token, MAX_KEY - 1);
        strncpy(command->args[command->argc].value, equals + 1, MAX_VALUE - 1);
        command->argc += 1;
    }
    return ST_OK;
}

bool lex_has(const Command *command, const char *key) {
    int index;
    for (index = 0; index < command->argc; ++index) {
        if (strcmp(command->args[index].key, key) == 0) return true;
    }
    return false;
}

static const Arg *find_arg(const Command *command, const char *key) {
    int index;
    for (index = 0; index < command->argc; ++index) {
        if (strcmp(command->args[index].key, key) == 0) return &command->args[index];
    }
    return NULL;
}

StatusCode lex_int(const Command *command, const char *key, bool required,
                   int64_t fallback, int64_t *value) {
    const Arg *arg = find_arg(command, key);
    const char *raw;
    size_t index = 0;
    size_t digits = 0;
    long long parsed;
    if (arg == NULL) {
        if (required) return ST_BAD_ARG;
        *value = fallback;
        return ST_OK;
    }
    raw = arg->value;
    if (raw[index] == '+' || raw[index] == '-') index += 1;
    while (raw[index] != '\0') {
        if (!isdigit((unsigned char)raw[index])) return ST_BAD_ARG;
        digits += 1;
        index += 1;
        if (digits > 10) return ST_BAD_ARG;
    }
    if (digits == 0) return ST_BAD_ARG;
    parsed = strtoll(arg->value, NULL, 10);
    if (parsed < -2147483648LL || parsed > 2147483647LL) return ST_BAD_ARG;
    *value = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_text(const Command *command, const char *key, bool required,
                    const char *fallback, const char **value) {
    const Arg *arg = find_arg(command, key);
    if (arg == NULL) {
        if (required) return ST_BAD_ARG;
        *value = fallback;
        return ST_OK;
    }
    if (arg->value[0] == '-' || arg->value[0] == '\0') return ST_BAD_ARG;
    *value = arg->value;
    return ST_OK;
}

StatusCode lex_ensure(const Command *command, const char *const *allowed) {
    int index;
    for (index = 0; index < command->argc; ++index) {
        int pos;
        for (pos = 0; allowed[pos] != NULL; ++pos) {
            if (strcmp(command->args[index].key, allowed[pos]) == 0) break;
        }
        if (allowed[pos] == NULL) return ST_SYNTAX;
    }
    return ST_OK;
}
