#include "common.h"

char g_error[24] = "SYNTAX";

void lex_fail(const char *code) {
    snprintf(g_error, sizeof(g_error), "%s", code);
}

int lex_split(const char *line, Tokens *out) {
    char buffer[1024];
    char *cursor;
    out->count = 0;
    snprintf(buffer, sizeof(buffer), "%s", line);
    cursor = strtok(buffer, " \t");
    while (cursor != NULL) {
        if (out->count >= MAX_TOKENS) { lex_fail("SYNTAX"); return 0; }
        snprintf(out->words[out->count], TOKEN_LEN, "%s", cursor);
        out->count += 1;
        cursor = strtok(NULL, " \t");
    }
    return 1;
}

int lex_int(const char *token, int low, int high, int *out) {
    int value = 0;
    size_t i;
    if (token[0] == '\0') { lex_fail("TYPE"); return 0; }
    for (i = 0; token[i] != '\0'; ++i) {
        if (token[i] < '0' || token[i] > '9') { lex_fail("TYPE"); return 0; }
        value = value * 10 + (token[i] - '0');
        if (value > high) { lex_fail("RANGE"); return 0; }
    }
    if (value < low || value > high) { lex_fail("RANGE"); return 0; }
    *out = value;
    return 1;
}

int lex_ident(const char *token, char *out) {
    size_t i;
    size_t length = strlen(token);
    if (length == 0 || length > 16 || !isalnum((unsigned char)token[0])) {
        lex_fail("ID"); return 0;
    }
    for (i = 0; i < length; ++i) {
        char ch = token[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            lex_fail("ID"); return 0;
        }
    }
    snprintf(out, 24, "%s", token);
    return 1;
}

int lex_arch(const char *token, int *out) {
    if (strcmp(token, "RUSH") == 0) *out = ARCH_RUSH;
    else if (strcmp(token, "CONTROL") == 0) *out = ARCH_CONTROL;
    else if (strcmp(token, "ECON") == 0) *out = ARCH_ECON;
    else if (strcmp(token, "HYBRID") == 0) *out = ARCH_HYBRID;
    else { lex_fail("ARG"); return 0; }
    return 1;
}

int lex_action(const char *token, int *out) {
    if (strcmp(token, "CLAIM") == 0) *out = ACT_CLAIM;
    else if (strcmp(token, "BUILD") == 0) *out = ACT_BUILD;
    else if (strcmp(token, "STRIKE") == 0) *out = ACT_STRIKE;
    else if (strcmp(token, "ADAPT") == 0) *out = ACT_ADAPT;
    else { lex_fail("ARG"); return 0; }
    return 1;
}

int lex_filter(const Tokens *tokens, int start, FilterSpec *spec) {
    int seen_arch = 0, seen_score = 0, seen_sort = 0, seen_limit = 0;
    int i;
    spec->has_arch = 0; spec->arch = ARCH_RUSH; spec->min_score = 0;
    spec->sort_by_id = 0; spec->limit = 5;
    for (i = start; i < tokens->count; ++i) {
        char key[32], raw[32], *eq;
        eq = strchr(tokens->words[i], '=');
        if (eq == NULL || eq == tokens->words[i]) { lex_fail("SYNTAX"); return 0; }
        if (strchr(eq + 1, '=') != NULL || eq[1] == '\0') { lex_fail("SYNTAX"); return 0; }
        snprintf(key, sizeof(key), "%.*s", (int)(eq - tokens->words[i]), tokens->words[i]);
        snprintf(raw, sizeof(raw), "%s", eq + 1);
        if (strcmp(key, "archetype") == 0) {
            if (seen_arch || !lex_arch(raw, &spec->arch)) return 0;
            seen_arch = 1; spec->has_arch = 1;
        } else if (strcmp(key, "min_score") == 0) {
            if (seen_score || !lex_int(raw, 0, 100000, &spec->min_score)) return 0;
            seen_score = 1;
        } else if (strcmp(key, "limit") == 0) {
            if (seen_limit || !lex_int(raw, 1, 50, &spec->limit)) return 0;
            seen_limit = 1;
        } else if (strcmp(key, "sort") == 0) {
            if (seen_sort) { lex_fail("SYNTAX"); return 0; }
            if (strcmp(raw, "id") == 0) spec->sort_by_id = 1;
            else if (strcmp(raw, "score") != 0) { lex_fail("ARG"); return 0; }
            seen_sort = 1;
        } else { lex_fail("SYNTAX"); return 0; }
    }
    return 1;
}
