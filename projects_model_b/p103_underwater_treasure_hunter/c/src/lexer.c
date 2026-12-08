#include "common.h"

int lex_tokenize(const char *line, char tokens[][TOKEN_MAX], int limit) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) { pos++; }
        if (line[pos] == '\0') { break; }
        if (count >= limit) { break; }
        size_t start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) { pos++; }
        size_t length = pos - start;
        if (length >= TOKEN_MAX) { length = TOKEN_MAX - 1; }
        memcpy(tokens[count], line + start, length);
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

int lex_parse_i64(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') { return 0; }
    size_t pos = 0;
    int negative = 0;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-'; pos++;
    }
    if (text[pos] == '\0') { return 0; }
    int64_t parsed = 0;
    for (; text[pos] != '\0'; pos++) {
        if (!isdigit((unsigned char)text[pos])) { return 0; }
        int digit = text[pos] - '0';
        if (parsed > (INT64_MAX - digit) / 10) { return 0; }
        parsed = parsed * 10 + digit;
    }
    *value = negative ? -parsed : parsed;
    return 1;
}

Parsed lex_parse_fields(char tokens[][TOKEN_MAX], int start, int count) {
    Parsed parsed;
    memset(&parsed, 0, sizeof(parsed));
    parsed.ok = 1;
    for (int i = start; i < start + count; i++) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i] || parsed.count >= 8) {
            parsed.ok = 0; parsed.bad = tokens[i]; return parsed;
        }
        *equals = '\0';
        for (int j = 0; j < parsed.count; j++) {
            if (strcmp(parsed.items[j].key, tokens[i]) == 0) {
                parsed.ok = 0; parsed.bad = tokens[i]; return parsed;
            }
        }
        snprintf(parsed.items[parsed.count].key, sizeof(parsed.items[0].key), "%s", tokens[i]);
        snprintf(parsed.items[parsed.count].value, sizeof(parsed.items[0].value), "%s", equals + 1);
        parsed.count++;
    }
    return parsed;
}

int lex_field_int(const Parsed *parsed, const char *key, int64_t fallback,
                  int64_t low, int64_t high, int64_t *out) {
    for (int i = 0; i < parsed->count; i++) {
        if (strcmp(parsed->items[i].key, key) == 0) {
            int64_t parsed_value = 0;
            if (!lex_parse_i64(parsed->items[i].value, &parsed_value)) { return 0; }
            if (parsed_value < low || parsed_value > high) { return 0; }
            *out = parsed_value;
            return 1;
        }
    }
    *out = fallback;
    return 1;
}

const char *lex_extra(const Parsed *parsed, const char *const *allowed, int count) {
    for (int i = 0; i < parsed->count; i++) {
        int known = 0;
        for (int j = 0; j < count; j++) {
            if (strcmp(parsed->items[i].key, allowed[j]) == 0) { known = 1; }
        }
        if (!known) { return parsed->items[i].key; }
    }
    return NULL;
}
