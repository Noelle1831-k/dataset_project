/* Strict line tokenizer and bounded scalar decoders. */
#include "common.h"

void lex_lower(const char *text, char *out, size_t cap) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    while (text[index] != '\0' && index + 1 < cap) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        out[index] = ch;
        index += 1;
    }
    out[index] = '\0';
}

int lex_parse_line(const char *raw, Parsed *out) {
    char work[WC_LINE_MAX];
    char *token;
    memset(out, 0, sizeof *out);
    snprintf(work, sizeof work, "%s", raw);
    token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return 0;
    }
    out->present = 1;
    if (strlen(token) >= CMD_MAX) {
        snprintf(out->error, sizeof out->error, "SYNTAX");
        return 1;
    }
    snprintf(out->command, sizeof out->command, "%s", token);
    for (size_t index = 0; out->command[index] != '\0'; index += 1) {
        out->command[index] = (char)toupper((unsigned char)out->command[index]);
    }
    if (strcmp(out->command, "EXIT") == 0 || strcmp(out->command, "QUIT") == 0) {
        return 1;
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *equal = strchr(token, '=');
        char key[KEY_MAX];
        char raw_key[KEY_MAX];
        if (equal == NULL || strchr(equal + 1, '=') != NULL || equal == token ||
            equal[1] == '\0' || out->nargs >= WC_ARG_MAX) {
            snprintf(out->error, sizeof out->error, "SYNTAX");
            out->nargs = 0;
            return 1;
        }
        if ((size_t)(equal - token) >= KEY_MAX ||
            strlen(equal + 1) >= VAL_MAX) {
            snprintf(out->error, sizeof out->error, "SYNTAX");
            out->nargs = 0;
            return 1;
        }
        snprintf(raw_key, sizeof raw_key, "%.*s", (int)(equal - token), token);
        lex_lower(raw_key, key, sizeof key);
        for (int index = 0; index < out->nargs; index += 1) {
            if (strcmp(out->keys[index], key) == 0) {
                snprintf(out->error, sizeof out->error, "SYNTAX");
                out->nargs = 0;
                return 1;
            }
        }
        snprintf(out->keys[out->nargs], KEY_MAX, "%s", key);
        snprintf(out->values[out->nargs], VAL_MAX, "%s", equal + 1);
        out->nargs += 1;
    }
    return 1;
}

int lex_parse_int(const char *text, long long low, long long high, long long *value) {
    size_t index = 0;
    int negative = 0;
    long long parsed = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    for (; text[index] != '\0'; index += 1) {
        int digit;
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        digit = text[index] - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        parsed = parsed * 10 + digit;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') {
            return 0;
        }
    }
    return 1;
}

int lex_valid_sector(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_' &&
            text[index] != '-') {
            return 0;
        }
    }
    return 1;
}

int lex_has(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->nargs; index += 1) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->nargs; index += 1) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->values[index];
        }
    }
    return NULL;
}

const char *lex_require_keys(const Parsed *parsed, const char *const required[],
                             int nreq, const char *const optional[], int nopt) {
    for (int index = 0; index < parsed->nargs; index += 1) {
        int allowed = 0;
        for (int pos = 0; pos < nreq; pos += 1) {
            if (strcmp(parsed->keys[index], required[pos]) == 0) {
                allowed = 1;
            }
        }
        for (int pos = 0; pos < nopt; pos += 1) {
            if (strcmp(parsed->keys[index], optional[pos]) == 0) {
                allowed = 1;
            }
        }
        if (!allowed) {
            return "SYNTAX";
        }
    }
    for (int pos = 0; pos < nreq; pos += 1) {
        if (!lex_has(parsed, required[pos])) {
            return "SYNTAX";
        }
    }
    return NULL;
}
