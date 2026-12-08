#include "common.h"

static bool key_char(char ch) {
    return islower((unsigned char)ch) || isdigit((unsigned char)ch) || ch == '_';
}

static bool id_start(char ch) {
    return islower((unsigned char)ch);
}

static bool id_body(char ch) {
    return id_start(ch) || isdigit((unsigned char)ch) || ch == '_';
}

bool lex_parse(const char *line, ParsedLine *out, char error[ERROR_SIZE]) {
    char buffer[1024];
    size_t length = strlen(line);
    size_t begin = 0;
    size_t end = length;
    size_t index = 0;
    memset(out, 0, sizeof(*out));
    while (begin < end && isspace((unsigned char)line[begin])) {
        begin++;
    }
    while (end > begin && isspace((unsigned char)line[end - 1])) {
        end--;
    }
    if (begin == end) {
        out->blank = true;
        return true;
    }
    if (end - begin >= sizeof(buffer)) {
        strcpy(error, "SYNTAX");
        return false;
    }
    memcpy(buffer, line + begin, end - begin);
    buffer[end - begin] = '\0';
    while (index < end - begin) {
        while (index < end - begin && isspace((unsigned char)buffer[index])) {
            index++;
        }
        if (index >= end - begin) {
            break;
        }
        size_t token_start = index;
        while (index < end - begin && !isspace((unsigned char)buffer[index])) {
            index++;
        }
        {
            size_t token_len = index - token_start;
            char token[256];
            char *equals;
            size_t pos;
            if (token_len >= sizeof(token)) {
                strcpy(error, "SYNTAX");
                return false;
            }
            memcpy(token, buffer + token_start, token_len);
            token[token_len] = '\0';
            if (out->nargs == 0 && out->command[0] == '\0') {
                if (token_len > MAX_ID || !isalpha((unsigned char)token[0])) {
                    strcpy(error, "SYNTAX");
                    return false;
                }
                for (pos = 0; pos < token_len; pos++) {
                    if (!isalpha((unsigned char)token[pos])) {
                        strcpy(error, "SYNTAX");
                        return false;
                    }
                    out->command[pos] = (char)toupper((unsigned char)token[pos]);
                }
                out->command[pos] = '\0';
                continue;
            }
            if (out->command[0] == '\0' || out->nargs >= MAX_ARGS) {
                strcpy(error, "SYNTAX");
                return false;
            }
            equals = strchr(token, '=');
            if (equals == NULL || strchr(equals + 1, '=') != NULL) {
                strcpy(error, "SYNTAX");
                return false;
            }
            token[equals - token] = '\0';
            if (!id_start(token[0]) || strlen(token) > MAX_KEY ||
                strlen(equals + 1) == 0 || strlen(equals + 1) > MAX_VALUE) {
                strcpy(error, "SYNTAX");
                return false;
            }
            for (pos = 0; token[pos] != '\0'; pos++) {
                if (!key_char(token[pos])) {
                    strcpy(error, "SYNTAX");
                    return false;
                }
            }
            for (size_t prior = 0; prior < out->nargs; prior++) {
                if (strcmp(out->args[prior].key, token) == 0) {
                    strcpy(error, "SYNTAX");
                    return false;
                }
            }
            strncpy(out->args[out->nargs].key, token, MAX_KEY);
            out->args[out->nargs].key[MAX_KEY] = '\0';
            strncpy(out->args[out->nargs].value, equals + 1, MAX_VALUE);
            out->args[out->nargs].value[MAX_VALUE] = '\0';
            out->nargs++;
        }
    }
    return true;
}

bool lex_int(const char *text, int64_t *out, char error[ERROR_SIZE]) {
    size_t index = 0;
    size_t digits;
    if (text[0] == '-') {
        index = 1;
    }
    digits = strlen(text) - index;
    if (digits < 1 || digits > 9) {
        strcpy(error, "SYNTAX");
        return false;
    }
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            strcpy(error, "SYNTAX");
            return false;
        }
    }
    *out = strtoll(text, NULL, 10);
    if (*out < -999999999LL || *out > 999999999LL) {
        strcpy(error, "RANGE");
        return false;
    }
    return true;
}

bool lex_id(const char *text, size_t *length, char error[ERROR_SIZE]) {
    size_t pos;
    size_t size = strlen(text);
    if (size < 1 || size > MAX_ID || !id_start(text[0])) {
        strcpy(error, "SYNTAX");
        return false;
    }
    for (pos = 0; pos < size; pos++) {
        if (!id_body(text[pos])) {
            strcpy(error, "SYNTAX");
            return false;
        }
    }
    *length = size;
    return true;
}

const char *lex_get(const ParsedLine *line, const char *key) {
    for (size_t index = 0; index < line->nargs; index++) {
        if (strcmp(line->args[index].key, key) == 0) {
            return line->args[index].value;
        }
    }
    return NULL;
}

bool lex_require(const ParsedLine *line, const char *required[], size_t nrequired,
                 const char *optional[], size_t noptional,
                 char error[ERROR_SIZE]) {
    for (size_t index = 0; index < line->nargs; index++) {
        bool allowed = false;
        for (size_t need = 0; need < nrequired; need++) {
            if (strcmp(line->args[index].key, required[need]) == 0) {
                allowed = true;
            }
        }
        for (size_t extra = 0; extra < noptional; extra++) {
            if (strcmp(line->args[index].key, optional[extra]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            strcpy(error, "SYNTAX");
            return false;
        }
    }
    for (size_t need = 0; need < nrequired; need++) {
        if (lex_get(line, required[need]) == NULL) {
            strcpy(error, "SYNTAX");
            return false;
        }
    }
    return true;
}
