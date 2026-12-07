#include "common.h"

static bool lex_space(char ch) {
    return isspace((unsigned char)ch) != 0;
}

static bool lex_key_ok(const char *key) {
    size_t len = strlen(key);
    size_t index = 0;
    if (len == 0 || len > 24) return false;
    for (index = 0; index < len; index++) {
        if (!isalnum((unsigned char)key[index]) && key[index] != '_') return false;
    }
    return true;
}

int lex_parse(const char *line, ParsedLine *out) {
    size_t len = 0;
    size_t pos = 0;
    size_t first = 0;
    size_t last = 0;
    int fields = 0;
    memset(out, 0, sizeof(*out));
    len = strlen(line);
    while (first < len && lex_space(line[first])) first++;
    last = len;
    while (last > first && lex_space(line[last - 1])) last--;
    if (first == last) {
        out->blank = 1;
        return 1;
    }
    pos = first;
    while (pos < last) {
        size_t start = 0;
        size_t stop = 0;
        size_t i = 0;
        while (pos < last && lex_space(line[pos])) pos++;
        start = pos;
        while (pos < last && !lex_space(line[pos])) pos++;
        stop = pos;
        fields++;
        if (fields == 1) {
            size_t clen = stop - start;
            if (clen == 0 || clen >= sizeof(out->command)) {
                strcpy(out->error, "SYNTAX");
                return 0;
            }
            for (i = 0; i < clen; i++) {
                if (!isalpha((unsigned char)line[start + i])) {
                    strcpy(out->error, "SYNTAX");
                    return 0;
                }
                out->command[i] = (char)toupper((unsigned char)line[start + i]);
            }
            out->command[clen] = '\0';
        } else {
            size_t equal = start;
            size_t klen = 0;
            size_t vlen = 0;
            int found = 0;
            for (i = start; i < stop; i++) {
                if (line[i] == '=') {
                    if (found) {
                        strcpy(out->error, "SYNTAX");
                        return 0;
                    }
                    equal = i;
                    found = 1;
                }
            }
            if (!found || out->ntoken >= EMP_MAX_KEYS) {
                strcpy(out->error, "SYNTAX");
                return 0;
            }
            klen = equal - start;
            vlen = stop - equal - 1;
            if (klen == 0 || klen > 24 || vlen == 0 || vlen > 40) {
                strcpy(out->error, "SYNTAX");
                return 0;
            }
            for (i = 0; i < klen; i++) out->tokens[out->ntoken].key[i] = line[start + i];
            out->tokens[out->ntoken].key[klen] = '\0';
            for (i = 0; i < vlen; i++) out->tokens[out->ntoken].value[i] = line[equal + 1 + i];
            out->tokens[out->ntoken].value[vlen] = '\0';
            if (!lex_key_ok(out->tokens[out->ntoken].key)) {
                strcpy(out->error, "SYNTAX");
                return 0;
            }
            for (i = 0; i < (size_t)out->ntoken; i++) {
                if (strcmp(out->tokens[i].key, out->tokens[out->ntoken].key) == 0) {
                    strcpy(out->error, "SYNTAX");
                    return 0;
                }
            }
            out->ntoken++;
        }
    }
    return 1;
}

const char *lex_value(const ParsedLine *line, const char *key) {
    int index = 0;
    for (index = 0; index < line->ntoken; index++) {
        if (strcmp(line->tokens[index].key, key) == 0) return line->tokens[index].value;
    }
    return NULL;
}

bool lex_uint(const ParsedLine *line, const char *key, int64_t minimum,
              int64_t maximum, int64_t *out) {
    const char *raw = lex_value(line, key);
    const char *cursor = raw;
    int64_t value = 0;
    if (raw == NULL || *raw == '\0') return false;
    if (*cursor == '+') cursor++;
    if (*cursor == '\0') return false;
    while (*cursor != '\0') {
        int digit = 0;
        if (!isdigit((unsigned char)*cursor)) return false;
        digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) return false;
        value = value * 10 + digit;
        cursor++;
    }
    if (value < minimum || value > maximum) return false;
    *out = value;
    return true;
}

bool lex_uint_default(const ParsedLine *line, const char *key, int64_t minimum,
                      int64_t maximum, int64_t fallback, int64_t *out) {
    if (lex_value(line, key) == NULL) {
        *out = fallback;
        return true;
    }
    return lex_uint(line, key, minimum, maximum, out);
}

bool lex_keys_only(const ParsedLine *line, const char *const *allowed, int nallowed) {
    int index = 0;
    int slot = 0;
    for (index = 0; index < line->ntoken; index++) {
        bool hit = false;
        for (slot = 0; slot < nallowed; slot++) {
            if (strcmp(line->tokens[index].key, allowed[slot]) == 0) hit = true;
        }
        if (!hit) return false;
    }
    return true;
}
