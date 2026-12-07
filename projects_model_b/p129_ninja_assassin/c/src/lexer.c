#include "common.h"
#include <errno.h>

void err_set(Err *err, const char *code) {
    snprintf(err->code, sizeof(err->code), "%s", code);
}

int lex_has(const Tokens *tokens, const char *key) {
    int i;
    for (i = 0; i < tokens->count; ++i) {
        if (strcmp(tokens->keys[i], key) == 0) return 1;
    }
    return 0;
}

const char *lex_get(const Tokens *tokens, const char *key) {
    int i;
    for (i = 0; i < tokens->count; ++i) {
        if (strcmp(tokens->keys[i], key) == 0) return tokens->vals[i];
    }
    return NULL;
}

void lex_upper(char *text) {
    for (; *text != '\0'; ++text) *text = (char)toupper((unsigned char)*text);
}

static int valid_key(const char *key) {
    if (key[0] == '\0' || !islower((unsigned char)key[0])) return 0;
    for (; *key != '\0'; ++key) {
        if (!islower((unsigned char)*key) && !isdigit((unsigned char)*key) && *key != '_') return 0;
    }
    return 1;
}

int lex_parse(const char *line, Tokens *out, Err *err) {
    static const char *commands[] = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT", NULL};
    const char *p = line;
    int i, found = 0;
    size_t n;
    memset(out, 0, sizeof(*out));
    while (isspace((unsigned char)*p)) ++p;
    if (*p == '\0') { err_set(err, "EMPTY"); return 0; }
    for (n = 0; *p != '\0' && !isspace((unsigned char)*p) && n < sizeof(out->cmd) - 1; ++p) out->cmd[n++] = *p;
    out->cmd[n] = '\0';
    if (*p != '\0' && !isspace((unsigned char)*p)) { err_set(err, "SYNTAX"); return 0; }
    lex_upper(out->cmd);
    for (i = 0; commands[i] != NULL; ++i) if (strcmp(commands[i], out->cmd) == 0) found = 1;
    if (!found) { err_set(err, "CMD"); return 0; }
    while (*p != '\0') {
        char key[24], val[64];
        int kn = 0, vn = 0;
        while (isspace((unsigned char)*p)) ++p;
        if (*p == '\0') break;
        while (*p != '\0' && *p != '=' && !isspace((unsigned char)*p)) {
            if (kn >= (int)sizeof(key) - 1) { err_set(err, "SYNTAX"); return 0; }
            key[kn++] = *p++;
        }
        if (*p != '=' || kn == 0) { err_set(err, "SYNTAX"); return 0; }
        key[kn] = '\0'; ++p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (vn >= (int)sizeof(val) - 1) { err_set(err, "SYNTAX"); return 0; }
            val[vn++] = *p++;
        }
        val[vn] = '\0';
        if (vn == 0 || !valid_key(key) || out->count >= MAX_TOKENS || lex_has(out, key)) {
            err_set(err, "SYNTAX"); return 0;
        }
        snprintf(out->keys[out->count], sizeof(out->keys[0]), "%s", key);
        snprintf(out->vals[out->count], sizeof(out->vals[0]), "%s", val);
        out->count += 1;
    }
    return 1;
}

int lex_uint(const char *text, int64_t low, int64_t high, int64_t *out, Err *err) {
    size_t i;
    long long value;
    char *end = NULL;
    if (text[0] == '\0' || (text[0] == '0' && text[1] != '\0')) { err_set(err, "TYPE"); return 0; }
    for (i = 0; text[i] != '\0'; ++i) if (!isdigit((unsigned char)text[i])) { err_set(err, "TYPE"); return 0; }
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') { err_set(err, "TYPE"); return 0; }
    if ((int64_t)value < low || (int64_t)value > high) { err_set(err, "RANGE"); return 0; }
    *out = (int64_t)value;
    return 1;
}

int lex_signed(const char *text, int64_t low, int64_t high, int64_t *out, Err *err) {
    size_t i;
    long long value;
    char *end = NULL;
    if (text[0] != '+' && text[0] != '-') { err_set(err, "TYPE"); return 0; }
    if (text[1] == '\0' || (text[1] == '0' && text[2] != '\0')) { err_set(err, "TYPE"); return 0; }
    for (i = 1; text[i] != '\0'; ++i) if (!isdigit((unsigned char)text[i])) { err_set(err, "TYPE"); return 0; }
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') { err_set(err, "TYPE"); return 0; }
    if ((int64_t)value < low || (int64_t)value > high) { err_set(err, "RANGE"); return 0; }
    *out = (int64_t)value;
    return 1;
}

int lex_id(const char *text, char out[16], Err *err) {
    size_t i, length = strlen(text);
    if (length == 0 || length > 12 || !isalpha((unsigned char)text[0])) { err_set(err, "TYPE"); return 0; }
    for (i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') { err_set(err, "TYPE"); return 0; }
    }
    snprintf(out, 16, "%s", text);
    return 1;
}

int lex_zone(const char *text, char out[16], Err *err) {
    size_t i, length = strlen(text);
    if (length == 0 || length > 12 || !islower((unsigned char)text[0]) || !isalpha((unsigned char)text[0])) {
        err_set(err, "TYPE"); return 0;
    }
    for (i = 0; i < length; ++i) {
        if (!islower((unsigned char)text[i]) && !isdigit((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') {
            err_set(err, "TYPE"); return 0;
        }
    }
    snprintf(out, 16, "%s", text);
    return 1;
}

int lex_choice(const char *text, const char *const choices[], char out[16], Err *err) {
    char upper[24];
    int i;
    size_t length = strlen(text);
    if (length == 0 || length >= sizeof(upper)) { err_set(err, "ARG"); return 0; }
    snprintf(upper, sizeof(upper), "%s", text);
    lex_upper(upper);
    for (i = 0; choices[i] != NULL; ++i) {
        if (strcmp(choices[i], upper) == 0) { snprintf(out, 16, "%s", upper); return 1; }
    }
    err_set(err, "ARG");
    return 0;
}

int lex_validate(const Tokens *tokens, const char *const required[], const char *const allowed[], Err *err) {
    int i, j, found;
    for (i = 0; i < tokens->count; ++i) {
        found = 0;
        for (j = 0; allowed[j] != NULL; ++j) if (strcmp(tokens->keys[i], allowed[j]) == 0) found = 1;
        if (!found) { err_set(err, "KEY"); return 0; }
    }
    for (i = 0; required[i] != NULL; ++i) {
        if (!lex_has(tokens, required[i])) { err_set(err, "ARG"); return 0; }
    }
    return 1;
}

void lines_init(Lines *lines) {
    lines->items = NULL;
    lines->count = 0;
    lines->cap = 0;
}

int lines_push(Lines *lines, const char *text) {
    char *copy;
    if (lines->count == lines->cap) {
        int cap = lines->cap == 0 ? 4 : lines->cap * 2;
        char **items = (char **)realloc(lines->items, (size_t)cap * sizeof(char *));
        if (items == NULL) return 0;
        lines->items = items;
        lines->cap = cap;
    }
    copy = (char *)malloc(strlen(text) + 1);
    if (copy == NULL) return 0;
    strcpy(copy, text);
    lines->items[lines->count++] = copy;
    return 1;
}

void lines_free(Lines *lines) {
    int i;
    for (i = 0; i < lines->count; ++i) free(lines->items[i]);
    free(lines->items);
    lines_init(lines);
}
