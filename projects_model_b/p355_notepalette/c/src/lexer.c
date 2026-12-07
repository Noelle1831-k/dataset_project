#include "common.h"

int lex_tokenize(const char *line, Parsed *out) {
    const char *p = line;
    char item[128];
    while (*p != '\0' && isspace((unsigned char)*p)) p++;
    if (*p == '\0') return 0;
    size_t n = 0;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (n + 1 >= sizeof(out->verb)) return -1;
        out->verb[n++] = (char)toupper((unsigned char)*p++);
    }
    out->verb[n] = '\0';
    out->opts.count = 0;
    while (true) {
        while (*p != '\0' && isspace((unsigned char)*p)) p++;
        if (*p == '\0') break;
        n = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (n + 1 >= sizeof(item)) return -1;
            item[n++] = *p++;
        }
        item[n] = '\0';
        char *at = strchr(item, '=');
        if (at == NULL || at == item || at[1] == '\0' || out->opts.count >= MAX_OPTIONS) return -1;
        *at = '\0';
        const char *key = item;
        for (const char *k = key; *k != '\0'; k++) {
            if (!islower((unsigned char)*k)) return -1;
        }
        for (int i = 0; i < out->opts.count; i++) {
            if (strcmp(out->opts.items[i].key, key) == 0) return -1;
        }
        Option *slot = &out->opts.items[out->opts.count++];
        snprintf(slot->key, sizeof(slot->key), "%s", key);
        snprintf(slot->value, sizeof(slot->value), "%s", at + 1);
    }
    return 1;
}

const char *lex_opt(const Options *opts, const char *key) {
    for (int i = 0; i < opts->count; i++) {
        if (strcmp(opts->items[i].key, key) == 0) return opts->items[i].value;
    }
    return NULL;
}

int lex_parse_uint(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return 0;
    int64_t value = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p)) return 0;
        value = value * 10 + (*p - '0');
        if (value > high) return 0;
    }
    if (value < low) return 0;
    *out = value;
    return 1;
}

int lex_parse_hex(const char *text, char out[8]) {
    if (text == NULL || strlen(text) != 6) return 0;
    for (int i = 0; i < 6; i++) {
        if (!isxdigit((unsigned char)text[i])) return 0;
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[6] = '\0';
    return 1;
}

int lex_parse_enum(const char *text, const char *const allowed[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(text, allowed[i]) == 0) return 1;
    }
    return 0;
}

int lex_check_keys(const Options *opts, const char *required[], int nr,
                   const char *optional[], int no) {
    for (int i = 0; i < opts->count; i++) {
        int found = 0;
        for (int j = 0; j < nr; j++) if (strcmp(opts->items[i].key, required[j]) == 0) found = 1;
        for (int j = 0; j < no; j++) if (strcmp(opts->items[i].key, optional[j]) == 0) found = 1;
        if (!found) return 0;
    }
    for (int j = 0; j < nr; j++) if (lex_opt(opts, required[j]) == NULL) return 0;
    return 1;
}

int lex_parse_word(const char *text, size_t maximum, char out[], size_t cap) {
    if (text == NULL || *text == '\0' || strlen(text) > maximum || strlen(text) >= cap) return 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (!isalnum((unsigned char)*p) && *p != '_' && *p != '-') return 0;
    }
    snprintf(out, cap, "%s", text);
    return 1;
}
