#include "common.h"

static void set_code(char *code, size_t cap, const char *text)
{
    snprintf(code, cap, "%s", text);
}

static void copy_lower(const char *raw, char *out, size_t cap)
{
    size_t index = 0;
    while (raw[index] != '\0' && index + 1 < cap) {
        out[index] = (char)tolower((unsigned char)raw[index]);
        ++index;
    }
    out[index] = '\0';
}

void lex_upper(const char *raw, char *out, size_t cap)
{
    size_t index = 0;
    while (raw[index] != '\0' && index + 1 < cap) {
        out[index] = (char)toupper((unsigned char)raw[index]);
        ++index;
    }
    out[index] = '\0';
}

const char *lex_get(const Command *cmd, const char *key)
{
    int index;
    for (index = 0; index < cmd->nargs; ++index) {
        if (strcmp(cmd->items[index].key, key) == 0) {
            return cmd->items[index].val;
        }
    }
    return NULL;
}

bool lex_has(const Command *cmd, const char *key)
{
    return lex_get(cmd, key) != NULL;
}

StatusCode lex_parse(const char *raw, Command *cmd, char *code, size_t code_cap)
{
    static const char *const VERBS[] = {
        "INIT", "RECRUIT", "MARCH", "FORTIFY", "TICK", "ROLLBACK",
        "INSPECT", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT",
    };
    char buf[MAX_LINE + 32];
    size_t len = strlen(raw);
    size_t begin = 0;
    size_t end = len;
    char *cursor;
    char *start;
    int index;
    while (begin < end && isspace((unsigned char)raw[begin])) ++begin;
    while (end > begin && isspace((unsigned char)raw[end - 1])) --end;
    if (begin == end) {
        set_code(code, code_cap, "EMPTY");
        return ST_EMPTY;
    }
    if (end - begin > MAX_LINE || end - begin >= sizeof buf) {
        set_code(code, code_cap, "TOO_LONG");
        return ST_BAD_ARG;
    }
    memcpy(buf, raw + begin, end - begin);
    buf[end - begin] = '\0';
    cursor = buf;
    start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor != '\0') {
        *cursor = '\0';
        ++cursor;
    }
    lex_upper(start, cmd->verb, MAX_VERB);
    for (index = 0; index < 12; ++index) {
        if (strcmp(cmd->verb, VERBS[index]) == 0) break;
    }
    if (index == 12) {
        set_code(code, code_cap, "UNKNOWN_CMD");
        return ST_BAD_ARG;
    }
    cmd->nargs = 0;
    while (*cursor != '\0') {
        char *equals;
        char key[MAX_KEY];
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        equals = strchr(start, '=');
        if (equals == NULL) {
            set_code(code, code_cap, "BAD_TOKEN");
            return ST_BAD_ARG;
        }
        *equals = '\0';
        if (*start == '\0' || *(equals + 1) == '\0') {
            set_code(code, code_cap, "BAD_ARG");
            return ST_BAD_ARG;
        }
        if (cmd->nargs >= MAX_ARGS) {
            set_code(code, code_cap, "TOO_MANY_ARGS");
            return ST_BAD_ARG;
        }
        copy_lower(start, key, sizeof key);
        for (index = 0; index < cmd->nargs; ++index) {
            if (strcmp(cmd->items[index].key, key) == 0) {
                set_code(code, code_cap, "DUP_KEY");
                return ST_BAD_ARG;
            }
        }
        snprintf(cmd->items[cmd->nargs].key, MAX_KEY, "%s", key);
        snprintf(cmd->items[cmd->nargs].val, MAX_VAL, "%s", equals + 1);
        ++cmd->nargs;
    }
    code[0] = '\0';
    return ST_OK;
}

/* typed decoders live with the tokenizer */
bool lex_int(const Command *cmd, const char *key, int64_t low, int64_t high,
             int64_t *out, char *code, size_t code_cap)
{
    const char *raw = lex_get(cmd, key);
    size_t start = 0;
    size_t index;
    int64_t value;
    if (raw == NULL) {
        snprintf(code, code_cap, "MISSING_ARG");
        return false;
    }
    if (raw[0] == '+' || raw[0] == '-') start = 1;
    if (raw[start] == '\0' || strlen(raw + start) > 12) {
        snprintf(code, code_cap, "BAD_ARG");
        return false;
    }
    for (index = start; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            snprintf(code, code_cap, "BAD_ARG");
            return false;
        }
    }
    value = strtoll(raw, NULL, 10);
    if (value < low || value > high) {
        snprintf(code, code_cap, "BAD_ARG");
        return false;
    }
    *out = value;
    code[0] = '\0';
    return true;
}

bool lex_token(const Command *cmd, const char *key, const char *const *allowed,
               int nallowed, char *out, size_t out_cap, char *code,
               size_t code_cap)
{
    const char *raw = lex_get(cmd, key);
    char value[MAX_VAL];
    int index;
    if (raw == NULL) {
        snprintf(code, code_cap, "MISSING_ARG");
        return false;
    }
    lex_upper(raw, value, sizeof value);
    for (index = 0; index < nallowed; ++index) {
        if (strcmp(value, allowed[index]) == 0) {
            snprintf(out, out_cap, "%s", value);
            code[0] = '\0';
            return true;
        }
    }
    snprintf(code, code_cap, "BAD_ARG");
    return false;
}

const char *lex_id(const Command *cmd, const char *key, char *out, size_t out_cap,
                   char *code, size_t code_cap)
{
    const char *raw = lex_get(cmd, key);
    if (raw == NULL) {
        snprintf(code, code_cap, "MISSING_ARG");
        return NULL;
    }
    lex_upper(raw, out, out_cap);
    code[0] = '\0';
    return out;
}
