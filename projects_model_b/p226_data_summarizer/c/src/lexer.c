#include "common.h"

static const char *const command_names[] = {
    "ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "SUMMARY", "LEADERBOARD"
};

static void upper_copy(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    dst[i] = '\0';
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_COMMAND";
        case ST_BAD_ID: return "BAD_ID";
        case ST_BAD_GROUP: return "BAD_GROUP";
        case ST_BAD_VALUE: return "BAD_VALUE";
        case ST_BAD_TAG: return "BAD_TAG";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY_HISTORY: return "EMPTY_HISTORY";
        case ST_CAPACITY: return "CAPACITY";
        case ST_INTERNAL: return "INTERNAL";
        default: return "OK";
    }
}

StatusCode lex_line(const char *raw, Lexed *out) {
    char work[512];
    char *token;
    int known = 0;
    size_t length = strlen(raw);
    if (length >= sizeof(work)) return ST_SYNTAX;
    memcpy(work, raw, length + 1);
    memset(out, 0, sizeof(*out));
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        out->blank = 1;
        return ST_OK;
    }
    upper_copy(out->command.cmd, sizeof(out->command.cmd), token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->command.argc >= MAX_ARGS) return ST_SYNTAX;
        if (strlen(token) >= MAX_ARG_LEN) return ST_SYNTAX;
        strcpy(out->command.args[out->command.argc], token);
        out->command.argc += 1;
    }
    if (strcmp(out->command.cmd, "EXIT") == 0 ||
        strcmp(out->command.cmd, "QUIT") == 0) {
        strcpy(out->command.cmd, "EXIT");
        out->exit = 1;
        return ST_OK;
    }
    for (size_t i = 0; i < sizeof(command_names) / sizeof(command_names[0]); i += 1) {
        if (strcmp(out->command.cmd, command_names[i]) == 0) {
            known = 1;
            break;
        }
    }
    return known ? ST_OK : ST_UNKNOWN;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high,
                         StatusCode error, int64_t *out) {
    int64_t value = 0;
    size_t length = strlen(text);
    if (length == 0 || length > 12) return error;
    for (size_t i = 0; i < length; i += 1) {
        if (text[i] < '0' || text[i] > '9') return error;
        value = value * 10 + (int64_t)(text[i] - '0');
    }
    if (value < low || value > high) return error;
    *out = value;
    return ST_OK;
}

StatusCode lex_options(const Command *command, const char *allowed[],
                       int allowed_count, Options *out) {
    memset(out, 0, sizeof(*out));
    for (int i = 0; i < command->argc; i += 1) {
        const char *arg = command->args[i];
        const char *equal = strchr(arg, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL) return ST_SYNTAX;
        size_t key_len = (size_t)(equal - arg);
        size_t val_len = strlen(equal + 1);
        if (key_len == 0 || key_len >= sizeof(out->items[0].key) || val_len == 0 ||
            val_len >= sizeof(out->items[0].val)) {
            return ST_BAD_ARG;
        }
        int found = 0;
        for (int k = 0; k < allowed_count; k += 1) {
            if (strlen(equal + 1) > 0 && key_len == strlen(allowed[k]) &&
                strncmp(arg, allowed[k], key_len) == 0) {
                found = 1;
                break;
            }
        }
        for (int k = 0; k < out->count; k += 1) {
            if (strncmp(out->items[k].key, arg, key_len) == 0 &&
                out->items[k].key[key_len] == '\0') return ST_BAD_ARG;
        }
        if (!found) return ST_BAD_ARG;
        strncpy(out->items[out->count].key, arg, key_len);
        out->items[out->count].key[key_len] = '\0';
        strcpy(out->items[out->count].val, equal + 1);
        out->count += 1;
    }
    return ST_OK;
}

const Option *lex_option(const Options *options, const char *key) {
    for (int i = 0; i < options->count; i += 1) {
        if (strcmp(options->items[i].key, key) == 0) return &options->items[i];
    }
    return NULL;
}
