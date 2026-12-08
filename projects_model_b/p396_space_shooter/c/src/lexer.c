#include "common.h"

static bool alpha_word(const char *text) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isalpha((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

bool lex_parse(const char *line, ParsedLine *out) {
    memset(out, 0, sizeof(*out));
    char text[256];
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        --length;
    }
    size_t first = 0;
    while (first < length && isspace((unsigned char)line[first])) {
        ++first;
    }
    length -= first;
    if (length == 0) {
        out->blank = true;
        return true;
    }
    if (length > 240 || length >= sizeof(text)) {
        out->syntax = true;
        return false;
    }
    memcpy(text, line + first, length);
    text[length] = '\0';
    char *save = NULL;
    char *token = strtok_r(text, " \t\r\n", &save);
    if (token == NULL || !alpha_word(token)) {
        out->syntax = true;
        return false;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    lex_lower(out->command);
    while ((token = strtok_r(NULL, " \t\r\n", &save)) != NULL) {
        if (out->field_count >= MAX_FIELDS) {
            out->syntax = true;
            return false;
        }
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL || eq == token || *(eq + 1) == '\0') {
            out->syntax = true;
            return false;
        }
        *eq = '\0';
        if (!alpha_word(token) || strlen(token) >= MAX_FIELD_KEY ||
            strlen(eq + 1) >= MAX_FIELD_VALUE) {
            out->syntax = true;
            return false;
        }
        snprintf(out->fields[out->field_count].key, MAX_FIELD_KEY, "%s", token);
        lex_lower(out->fields[out->field_count].key);
        snprintf(out->fields[out->field_count].value, MAX_FIELD_VALUE, "%s", eq + 1);
        for (int i = 0; i < out->field_count; ++i) {
            if (strcmp(out->fields[i].key, out->fields[out->field_count].key) == 0) {
                out->syntax = true;
                return false;
            }
        }
        out->field_count += 1;
    }
    return true;
}

bool lex_int(const char *text, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *body = text;
    bool negative = *body == '-';
    if (negative) {
        body += 1;
    }
    size_t length = strlen(body);
    if (length == 0 || length > 9 || (negative && strcmp(body, "0") == 0)) {
        return false;
    }
    for (const char *p = body; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
    }
    *value = strtoll(text, NULL, 10);
    return true;
}

bool lex_word(const char *text, char *out, size_t size) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 16 || length >= size) {
        return false;
    }
    if (!isalpha((unsigned char)text[0]) && text[0] != '_') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isalnum((unsigned char)*p) && *p != '_') {
            return false;
        }
    }
    memcpy(out, text, length + 1);
    return true;
}

const char *lex_get(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->field_count; ++i) {
        if (strcmp(parsed->fields[i].key, key) == 0) {
            return parsed->fields[i].value;
        }
    }
    return NULL;
}

const char *lex_require(const ParsedLine *parsed, const char *const *required, int nreq,
                        const char *const *optional, int nopt) {
    for (int i = 0; i < nreq; ++i) {
        if (lex_get(parsed, required[i]) == NULL) {
            return "ARG";
        }
    }
    for (int i = 0; i < parsed->field_count; ++i) {
        bool allowed = false;
        for (int j = 0; j < nreq; ++j) {
            if (strcmp(parsed->fields[i].key, required[j]) == 0) {
                allowed = true;
            }
        }
        for (int j = 0; j < nopt; ++j) {
            if (strcmp(parsed->fields[i].key, optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return "ARG";
        }
    }
    return NULL;
}

void lex_lower(char *text) {
    for (char *p = text; *p != '\0'; ++p) {
        *p = (char)tolower((unsigned char)*p);
    }
}

const char *lex_bad(const char *code) {
    printf("ERR %s\n", code);
    return code;
}
