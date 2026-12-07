#include "common.h"

#define INT_DIGITS 12

static bool lex_alpha(const char *text)
{
    if (text[0] == '\0') {
        return false;
    }
    for (const char *p = text; *p != '\0'; p++) {
        if (!isalpha((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

const char *lex_parse_line(const char *raw, Line *line)
{
    char tokens[MAX_TOKENS + 1][VALUE_CAP];
    int count = 0;
    const char *p = raw;
    line->verb[0] = '\0';
    line->count = 0;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        int len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (len >= VALUE_CAP - 1 || count >= MAX_TOKENS + 1) {
                return "SYNTAX";
            }
            tokens[count][len] = *p;
            len++;
            p++;
        }
        tokens[count][len] = '\0';
        count++;
    }
    if (count == 0) {
        return "EMPTY";
    }
    if (!lex_alpha(tokens[0])) {
        return "SYNTAX";
    }
    size_t vlen = strlen(tokens[0]);
    if (vlen >= VERB_CAP) {
        return "SYNTAX";
    }
    for (size_t i = 0; i <= vlen; i++) {
        line->verb[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    line->count = count - 1;
    for (int i = 1; i < count; i++) {
        memcpy(line->words[i - 1], tokens[i], strlen(tokens[i]) + 1);
    }
    return NULL;
}

const char *lex_parse_fields(const Line *line, Fields *fields)
{
    fields->count = 0;
    for (int i = 0; i < line->count; i++) {
        const char *item = line->words[i];
        const char *eq = strchr(item, '=');
        if (eq == NULL || eq == item || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) {
            return "SYNTAX";
        }
        size_t klen = (size_t)(eq - item);
        if (klen >= KEY_CAP) {
            return "SYNTAX";
        }
        if (fields->count >= MAX_FIELDS) {
            return "SYNTAX";
        }
        Field *slot = &fields->items[fields->count];
        for (size_t j = 0; j < klen; j++) {
            char ch = (char)tolower((unsigned char)item[j]);
            if (!isalnum((unsigned char)ch) && ch != '_') {
                return "SYNTAX";
            }
            slot->key[j] = ch;
        }
        slot->key[klen] = '\0';
        size_t vlen = strlen(eq + 1);
        if (vlen >= VALUE_CAP) {
            return "SYNTAX";
        }
        for (int j = 0; j < fields->count; j++) {
            if (strcmp(fields->items[j].key, slot->key) == 0) {
                return "SYNTAX";
            }
        }
        memcpy(slot->value, eq + 1, vlen + 1);
        fields->count++;
    }
    return NULL;
}

const char *lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    const char *p = text;
    bool negative = false;
    if (*p == '+' || *p == '-') {
        negative = (*p == '-');
        p++;
    }
    if (*p == '\0') {
        return "BAD_ARG";
    }
    for (const char *q = p; *q != '\0'; q++) {
        if (!isdigit((unsigned char)*q)) {
            return "BAD_ARG";
        }
    }
    if (strlen(p) > INT_DIGITS) {
        return "RANGE";
    }
    int64_t value = 0;
    for (; *p != '\0'; p++) {
        value = value * 10 + (*p - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

const char *lex_require(const Fields *fields, const char *key, const char **out)
{
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->items[i].key, key) == 0) {
            *out = fields->items[i].value;
            return NULL;
        }
    }
    return "BAD_ARG";
}

bool lex_has(const Fields *fields, const char *key)
{
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->items[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_require_choice(const Fields *fields, const char *key,
                              const char *const *options, int count,
                              char *out, size_t cap)
{
    const char *raw = NULL;
    const char *err = lex_require(fields, key, &raw);
    if (err != NULL) {
        return err;
    }
    size_t len = strlen(raw);
    if (len >= cap) {
        return "BAD_ARG";
    }
    for (size_t i = 0; i <= len; i++) {
        out[i] = (char)toupper((unsigned char)raw[i]);
    }
    for (int i = 0; i < count; i++) {
        if (strcmp(out, options[i]) == 0) {
            return NULL;
        }
    }
    return "BAD_ARG";
}

const char *lex_reject_extra(const Fields *fields, const char *const *allowed, int count)
{
    for (int i = 0; i < fields->count; i++) {
        bool known = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(fields->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "BAD_ARG";
        }
    }
    return NULL;
}
