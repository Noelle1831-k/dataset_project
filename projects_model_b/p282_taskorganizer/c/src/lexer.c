#include "common.h"

static bool key_in_list(const char *list, const char *key) {
    size_t wanted = strlen(key);
    const char *cursor = list;
    while (*cursor != '\0') {
        while (*cursor == ' ') cursor++;
        const char *start = cursor;
        while (*cursor != '\0' && *cursor != ' ') cursor++;
        if ((size_t)(cursor - start) == wanted && strncmp(start, key, wanted) == 0) return true;
    }
    return false;
}

const char *lex_find(const Line *line, const char *key) {
    int i;
    for (i = 0; i < line->nargs; i++) {
        if (strcmp(line->args[i].key, key) == 0) return line->args[i].value;
    }
    return NULL;
}

StatusCode lex_line(const char *text, Line *out, const char **err) {
    char copy[2048];
    char *p;
    int count = 0;
    *err = "SYNTAX";
    if (strlen(text) >= sizeof(copy)) return ST_BAD_ARG;
    strcpy(copy, text);
    out->nargs = 0;
    p = copy;
    while (*p != '\0') {
        char *start;
        while (*p != '\0' && isspace((unsigned char)*p)) p++;
        if (*p == '\0') break;
        start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) p++;
        if (*p != '\0') *p++ = '\0';
        if (count == 0) {
            size_t i;
            if (strlen(start) >= sizeof(out->command)) return ST_BAD_ARG;
            strcpy(out->command, start);
            for (i = 0; out->command[i] != '\0'; i++) out->command[i] = (char)toupper((unsigned char)out->command[i]);
        } else {
            char *eq = strchr(start, '=');
            size_t key_len;
            if (out->nargs >= MAX_ARGS || eq == NULL || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) return ST_BAD_ARG;
            key_len = (size_t)(eq - start);
            if (key_len == 0 || key_len >= sizeof(out->args[0].key) || strlen(eq + 1) >= sizeof(out->args[0].value)) return ST_BAD_ARG;
            strncpy(out->args[out->nargs].key, start, key_len);
            out->args[out->nargs].key[key_len] = '\0';
            strcpy(out->args[out->nargs].value, eq + 1);
            out->nargs++;
        }
        count++;
    }
    if (count == 0) return ST_BAD_ARG;
    for (int i = 0; i < out->nargs; i++) {
        for (int j = i + 1; j < out->nargs; j++) {
            if (strcmp(out->args[i].key, out->args[j].key) == 0) return ST_BAD_ARG;
        }
    }
    *err = NULL;
    return ST_OK;
}

StatusCode lex_int(const char *value, int lo, int hi, int *out, const char **err) {
    const char *p = value;
    int sign = 1;
    int64_t number = 0;
    *err = "SYNTAX";
    if (value == NULL || *p == '\0') return ST_BAD_ARG;
    if (*p == '+' || *p == '-') { if (*p == '-') sign = -1; p++; }
    if (*p == '\0') return ST_BAD_ARG;
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) return ST_BAD_ARG;
        number = number * 10 + (*p - '0');
        if (number > 1000000) return ST_BAD_ARG;
        p++;
    }
    number *= sign;
    if (number < lo || number > hi) return ST_BAD_ARG;
    *out = (int)number;
    *err = NULL;
    return ST_OK;
}

StatusCode lex_id(const char *value, char *out, const char **err) {
    size_t i;
    *err = "SYNTAX";
    if (value == NULL || strlen(value) < 1 || strlen(value) > MAX_ID) return ST_BAD_ARG;
    for (i = 0; value[i] != '\0'; i++) {
        if (!isalnum((unsigned char)value[i]) && value[i] != '_' && value[i] != '-') return ST_BAD_ARG;
    }
    strcpy(out, value);
    *err = NULL;
    return ST_OK;
}

StatusCode lex_ensure(const Line *line, const char *allowed, const char *required, const char **err) {
    const char *cursor;
    *err = "SYNTAX";
    for (int i = 0; i < line->nargs; i++) {
        if (!key_in_list(allowed, line->args[i].key)) return ST_BAD_ARG;
    }
    cursor = required;
    while (*cursor != '\0') {
        const char *start;
        size_t len;
        while (*cursor == ' ') cursor++;
        if (*cursor == '\0') break;
        start = cursor;
        while (*cursor != '\0' && *cursor != ' ') cursor++;
        len = (size_t)(cursor - start);
        {
            int found = 0;
            for (int i = 0; i < line->nargs; i++) {
                if (strlen(line->args[i].key) == len && strncmp(line->args[i].key, start, len) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) return ST_BAD_ARG;
        }
    }
    *err = NULL;
    return ST_OK;
}
