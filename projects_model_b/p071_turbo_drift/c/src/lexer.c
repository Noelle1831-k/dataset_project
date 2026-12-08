#include "common.h"

const char *status_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_UNKNOWN_COMMAND: return "UNKNOWN_COMMAND";
    default: return "SYNTAX";
    }
}

int64_t lex_decode_int(const char *text, StatusCode *status) {
    if (text == NULL || text[0] == '\0') { *status = ST_BAD_ARG; return 0; }
    size_t start = text[0] == '-' ? 1 : 0;
    if (text[start] == '\0') { *status = ST_BAD_ARG; return 0; }
    int64_t value = 0;
    for (size_t i = start; text[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)text[i])) { *status = ST_BAD_ARG; return 0; }
        value = value * 10 + (text[i] - '0');
        if (value > 2000000000LL) { *status = ST_BAD_ARG; return 0; }
    }
    *status = ST_OK;
    return start == 1 ? -value : value;
}

StatusCode lex_decode_text(const char *text, char *out, size_t out_size, size_t max_len) {
    if (text == NULL) return ST_BAD_ARG;
    size_t len = strlen(text);
    if (len == 0 || len > max_len || len >= out_size) return ST_BAD_ARG;
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        bool ok = isalnum((unsigned char)ch) || ch == '_' || ch == '-';
        if (!ok) return ST_BAD_ARG;
    }
    memcpy(out, text, len + 1);
    return ST_OK;
}

static bool copy_field(Field *field, const char *key, const char *value) {
    if (strlen(key) >= sizeof(field->key) || strlen(value) >= sizeof(field->value)) return false;
    strcpy(field->key, key);
    strcpy(field->value, value);
    return true;
}

int lex_tokenize(const char *line, Lexed *out, StatusCode *status) {
    char work[2048];
    size_t length = strlen(line);
    if (length >= sizeof(work)) { *status = ST_SYNTAX; return -1; }
    memcpy(work, line, length + 1);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) return 0;
    out->count = 0;
    if (strlen(token) >= sizeof(out->command)) { *status = ST_SYNTAX; return -1; }
    for (size_t i = 0; token[i] != '\0'; ++i) {
        if (!isalpha((unsigned char)token[i])) { *status = ST_SYNTAX; return -1; }
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[strlen(token)] = '\0';
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL || eq == token || eq[1] == '\0') {
            *status = ST_SYNTAX; return -1;
        }
        *eq = '\0';
        char *key = token;
        for (size_t i = 0; key[i] != '\0'; ++i) {
            if (!(isalnum((unsigned char)key[i]) || key[i] == '_')) { *status = ST_SYNTAX; return -1; }
            key[i] = (char)tolower((unsigned char)key[i]);
        }
        for (int i = 0; i < out->count; ++i) {
            if (strcmp(out->fields[i].key, key) == 0) { *status = ST_SYNTAX; return -1; }
        }
        if (out->count >= TD_MAX_FIELDS || !copy_field(&out->fields[out->count], key, eq + 1)) {
            *status = ST_SYNTAX; return -1;
        }
        out->count += 1;
    }
    *status = ST_OK;
    return 1;
}

const char *lex_get(const Lexed *line, const char *key) {
    for (int i = 0; i < line->count; ++i) {
        if (strcmp(line->fields[i].key, key) == 0) return line->fields[i].value;
    }
    return NULL;
}

StatusCode lex_require(const Lexed *line, const char *const *required, int nreq,
                       const char *const *optional, int nopt) {
    for (int i = 0; i < nreq; ++i) if (lex_get(line, required[i]) == NULL) return ST_BAD_ARG;
    for (int i = 0; i < line->count; ++i) {
        bool known = false;
        for (int j = 0; j < nreq; ++j) if (strcmp(line->fields[i].key, required[j]) == 0) known = true;
        for (int j = 0; j < nopt; ++j) if (strcmp(line->fields[i].key, optional[j]) == 0) known = true;
        if (!known) return ST_BAD_ARG;
    }
    return ST_OK;
}
