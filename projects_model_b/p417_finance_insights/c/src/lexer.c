#include "common.h"

static void copy_token(char out[MAX_TOKEN], const char *start, size_t length) {
    if (length >= MAX_TOKEN) length = MAX_TOKEN - 1;
    memcpy(out, start, length);
    out[length] = '\0';
}

bool lex_tokenize(const char *text, Line *line) {
    size_t pos = 0;
    int slot = 0;
    line->argc = 0;
    line->command[0] = '\0';
    while (text[pos] != '\0') {
        while (text[pos] != '\0' && isspace((unsigned char)text[pos])) pos++;
        size_t start = pos;
        while (text[pos] != '\0' && !isspace((unsigned char)text[pos])) pos++;
        if (pos == start) continue;
        size_t length = pos - start;
        if (slot == 0) {
            copy_token(line->command, text + start, length);
            for (size_t i = 0; line->command[i] != '\0'; i++) {
                line->command[i] = (char)toupper((unsigned char)line->command[i]);
            }
        } else if (slot <= MAX_TOKENS) {
            copy_token(line->args[slot - 1], text + start, length);
            line->argc++;
        } else {
            line->argc = MAX_TOKENS + 1;
        }
        slot++;
    }
    return slot > 0;
}

bool lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *value) {
    if (text == NULL || text[0] == '\0' || text[0] == '+' || text[0] == '-') return false;
    int64_t parsed = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p)) return false;
        int digit = *p - '0';
        if (parsed > (high - digit) / 10) return false;
        parsed = parsed * 10 + digit;
    }
    if (parsed < low || parsed > high) return false;
    *value = parsed;
    return true;
}

bool lex_ident(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) return false;
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool lex_label(const char *text) { return lex_ident(text); }

bool lex_kind(const char *text, char out[16]) {
    size_t length = strlen(text);
    if (length >= 16) return false;
    for (size_t i = 0; i <= length; i++) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    return strcmp(out, "income") == 0 || strcmp(out, "expense") == 0;
}

bool lex_arity(const char *command, int argc) {
    if (strcmp(command, "ACCOUNT") == 0) return argc == 2;
    if (strcmp(command, "RECORD") == 0) return argc == 5;
    if (strcmp(command, "UPDATE") == 0) return argc == 3;
    if (strcmp(command, "REMOVE") == 0) return argc == 1;
    if (strcmp(command, "FILTER") == 0) return argc == 4;
    if (strcmp(command, "ROLLBACK") == 0) return argc == 1;
    if (strcmp(command, "REPORT") == 0) return argc == 1 || argc == 2;
    return false;
}
