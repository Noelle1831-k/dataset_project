#include "common.h"

int lex_parse_int(const char *text, int *value) {
    if (text == NULL || *text == '\0') return 0;
    size_t start = text[0] == '-' ? 1 : 0;
    size_t digits = strlen(text) - start;
    if (digits < 1 || digits > 9) return 0;
    for (size_t i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') return 0;
    }
    *value = (int)strtol(text, NULL, 10);
    return 1;
}

bool lex_is_word(const char *text, int limit) {
    if (text == NULL) return false;
    int length = (int)strlen(text);
    if (length < 1 || length > limit) return false;
    for (int i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i])) return false;
    }
    return true;
}

bool lex_has(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->keys[i], key) == 0) return true;
    }
    return false;
}

const char *lex_get(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->keys[i], key) == 0) return fields->values[i];
    }
    return NULL;
}

Decoded lex_decode(const char *raw) {
    Decoded result;
    memset(&result, 0, sizeof(result));
    char work[512];
    strncpy(work, raw, sizeof(work) - 1);
    work[sizeof(work) - 1] = '\0';
    char *tokens[16];
    int count = 0;
    for (char *tok = strtok(work, " \t\r\n"); tok != NULL;
         tok = strtok(NULL, " \t\r\n")) {
        if (count < 16) tokens[count++] = tok;
    }
    if (count == 0) {
        result.blank = true;
        return result;
    }
    if (strlen(tokens[0]) >= sizeof(result.command)) {
        strcpy(result.error, "SYNTAX");
        return result;
    }
    strcpy(result.command, tokens[0]);
    for (int i = 1; i < count; i++) {
        char *first = strchr(tokens[i], '=');
        if (first == NULL || strchr(first + 1, '=') != NULL) {
            strcpy(result.error, "SYNTAX");
            return result;
        }
        if (first == tokens[i] || first[1] == '\0' || result.fields.count >= MAX_FIELDS) {
            strcpy(result.error, "ARG");
            return result;
        }
        char *key = tokens[i];
        *first = '\0';
        const char *value = first + 1;
        if (lex_has(&result.fields, key) || strlen(key) >= 16 || strlen(value) >= 40) {
            strcpy(result.error, "ARG");
            return result;
        }
        int slot = result.fields.count++;
        strcpy(result.fields.keys[slot], key);
        strcpy(result.fields.values[slot], value);
    }
    return result;
}

int lex_require(const Fields *fields, const char *const *allowed, int na,
                const char *const *required, int nr) {
    for (int i = 0; i < fields->count; i++) {
        bool found = false;
        for (int j = 0; j < na; j++) {
            if (strcmp(fields->keys[i], allowed[j]) == 0) found = true;
        }
        if (!found) return 0;
    }
    for (int i = 0; i < nr; i++) {
        if (!lex_has(fields, required[i])) return 0;
    }
    return 1;
}
