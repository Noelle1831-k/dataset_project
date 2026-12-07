#include "common.h"
#include <errno.h>

static const Arg *find_arg(const Command *command, const char *key) {
    int index;
    for (index = 0; index < command->count; ++index) {
        if (strcmp(command->args[index].key, key) == 0) return &command->args[index];
    }
    return NULL;
}

void lex_lower(char *value) {
    char *cursor = value;
    while (*cursor != '\0') { *cursor = (char)tolower((unsigned char)*cursor); cursor++; }
}

int lex_tokenize(const char *line, Command *command, char err[ERR_CAP]) {
    const char *cursor = line;
    command->count = 0;
    while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r') cursor++;
    if (*cursor == '\0' || *cursor == '\n') return 0;
    size_t length = 0;
    while (cursor[length] != '\0' && !isspace((unsigned char)cursor[length])) length++;
    if (length == 0 || length >= sizeof(command->name)) { strcpy(err, "SYNTAX"); return -1; }
    memcpy(command->name, cursor, length);
    command->name[length] = '\0';
    for (size_t i = 0; i < length; ++i) command->name[i] = (char)toupper((unsigned char)command->name[i]);
    cursor += length;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') cursor++;
        if (*cursor == '\0') break;
        length = 0;
        while (cursor[length] != '\0' && !isspace((unsigned char)cursor[length])) length++;
        if (command->count >= MAX_ARGS) { strcpy(err, "TOO_MANY_ARGS"); return -1; }
        const char *equal = memchr(cursor, '=', length);
        if (equal == NULL || equal == cursor || equal + 1 == cursor + length) { strcpy(err, "SYNTAX"); return -1; }
        size_t key_len = (size_t)(equal - cursor);
        size_t value_len = length - key_len - 1;
        if (key_len >= sizeof(command->args[0].key) || value_len >= sizeof(command->args[0].value)) {
            strcpy(err, "SYNTAX"); return -1;
        }
        Arg *arg = &command->args[command->count];
        memcpy(arg->key, cursor, key_len); arg->key[key_len] = '\0';
        memcpy(arg->value, equal + 1, value_len); arg->value[value_len] = '\0';
        lex_lower(arg->key);
        if (find_arg(command, arg->key) != NULL) { strcpy(err, "DUP_ARG"); return -1; }
        command->count++;
        cursor += length;
    }
    return 1;
}

const char *lex_arg(const Command *command, const char *key, const char *fallback) {
    const Arg *arg = find_arg(command, key);
    return arg == NULL ? fallback : arg->value;
}

int lex_int(const Command *command, const char *key, int64_t minimum, int64_t maximum,
            int required, int64_t fallback, int64_t *value, char err[ERR_CAP]) {
    const Arg *arg = find_arg(command, key);
    if (arg == NULL) {
        if (required) { strcpy(err, "MISSING_ARG"); return 0; }
        *value = fallback; return 1;
    }
    const char *text = arg->value;
    if (*text == '+' || *text == '-') text++;
    if (*text == '\0') { strcpy(err, "BAD_INT"); return 0; }
    for (const char *digit = text; *digit != '\0'; ++digit) {
        if (!isdigit((unsigned char)*digit)) { strcpy(err, "BAD_INT"); return 0; }
    }
    errno = 0;
    char *end = NULL;
    int64_t parsed = (int64_t)strtoll(arg->value, &end, 10);
    if (errno != 0 || end == NULL || *end != '\0') { strcpy(err, "BAD_INT"); return 0; }
    if (parsed < minimum || parsed > maximum) { strcpy(err, "BAD_RANGE"); return 0; }
    *value = parsed;
    return 1;
}

int lex_choice(const Command *command, const char *key, const char *const choices[], int choice_count,
               const char *fallback, char *value, char err[ERR_CAP]) {
    const Arg *arg = find_arg(command, key);
    if (arg == NULL) {
        if (fallback == NULL) { strcpy(err, "MISSING_ARG"); return 0; }
        strcpy(value, fallback); return 1;
    }
    strcpy(value, arg->value);
    lex_lower(value);
    for (int index = 0; index < choice_count; ++index) {
        if (strcmp(value, choices[index]) == 0) return 1;
    }
    strcpy(err, "BAD_CHOICE");
    return 0;
}

int lex_tags(const Command *command, const char *key, char out[MAX_TAGS][TAG_CAP], int *count, char err[ERR_CAP]) {
    const Arg *arg = find_arg(command, key);
    *count = 0;
    if (arg == NULL) return 1;
    const char *cursor = arg->value;
    while (*cursor != '\0') {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (length > 0) {
            if (length >= TAG_CAP || *count >= MAX_TAGS) { strcpy(err, "BAD_TAG"); return 0; }
            memcpy(out[*count], cursor, length); out[*count][length] = '\0';
            (*count)++;
        }
        if (comma == NULL) break;
        cursor = comma + 1;
    }
    return 1;
}

int lex_reject(const Command *command, const char *const allowed[], char err[ERR_CAP]) {
    for (int index = 0; index < command->count; ++index) {
        int matched = 0;
        for (int valid = 0; allowed[valid] != NULL; ++valid) {
            if (strcmp(command->args[index].key, allowed[valid]) == 0) { matched = 1; break; }
        }
        if (!matched) { strcpy(err, "UNKNOWN_ARG"); return 0; }
    }
    return 1;
}
