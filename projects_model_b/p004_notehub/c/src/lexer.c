#include "common.h"

static int lex_append_field(LexRequest *request, const char *key,
                            const char *value) {
    int index;
    if (request->count >= NOTE_FIELDS) {
        return 0;
    }
    for (index = 0; index < request->count; index++) {
        if (strcmp(request->fields[index].key, key) == 0) {
            return 0;
        }
    }
    snprintf(request->fields[request->count].key, NOTE_KEY, "%s", key);
    snprintf(request->fields[request->count].value, NOTE_VALUE, "%s", value);
    request->count++;
    return 1;
}

StatusCode lex_parse(const char *line, LexRequest *request) {
    char buffer[NOTE_LINE + 1];
    char *token;
    size_t length;
    size_t start = 0;
    size_t finish;
    request->count = 0;
    length = strlen(line);
    while (start < length && isspace((unsigned char)line[start])) {
        start++;
    }
    finish = length;
    while (finish > start && isspace((unsigned char)line[finish - 1])) {
        finish--;
    }
    if (finish <= start || finish - start > NOTE_LINE) {
        return ST_SYNTAX;
    }
    memcpy(buffer, line + start, finish - start);
    buffer[finish - start] = '\0';
    token = strtok(buffer, " \t\r\n");
    if (token == NULL || strlen(token) >= NOTE_KEY) {
        return ST_SYNTAX;
    }
    strcpy(request->command, token);
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        char key[NOTE_KEY];
        char value[NOTE_VALUE];
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        if (equals == token || equals[1] == '\0') {
            return ST_BAD_ARG;
        }
        if ((size_t)(equals - token) >= NOTE_KEY ||
            strlen(equals + 1) >= NOTE_VALUE) {
            return ST_BAD_ARG;
        }
        memcpy(key, token, (size_t)(equals - token));
        key[equals - token] = '\0';
        strcpy(value, equals + 1);
        if (!lex_append_field(request, key, value)) {
            return ST_BAD_ARG;
        }
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

const LexField *lex_find(const LexRequest *request, const char *key) {
    int index;
    for (index = 0; index < request->count; index++) {
        if (strcmp(request->fields[index].key, key) == 0) {
            return &request->fields[index];
        }
    }
    return NULL;
}

bool lex_check_keys(const LexRequest *request, const char **allowed, int count) {
    int index;
    int check;
    for (index = 0; index < request->count; index++) {
        bool known = false;
        for (check = 0; check < count; check++) {
            if (strcmp(request->fields[index].key, allowed[check]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const char *raw, int64_t *value) {
    size_t index = 0;
    bool negative = false;
    int64_t parsed = 0;
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (raw[index] == '\0') {
        return false;
    }
    for (; raw[index] != '\0'; index++) {
        int digit;
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        digit = raw[index] - '0';
        if (parsed > (NOTE_SAFE_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

StatusCode lex_int_field(const LexRequest *request, const char *key,
                         int64_t minimum, int64_t maximum, bool required,
                         int64_t fallback, int64_t *value) {
    const LexField *field = lex_find(request, key);
    if (field == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *value = fallback;
        return ST_OK;
    }
    if (!lex_decode_int(field->value, value)) {
        return ST_BAD_ARG;
    }
    if (*value < minimum || *value > maximum) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode lex_text_field(const LexRequest *request, const char *key,
                          bool required, const char *fallback, char *output) {
    const LexField *field = lex_find(request, key);
    if (field == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        snprintf(output, NOTE_TEXT, "%s", fallback);
        return ST_OK;
    }
    if (!dom_is_text(field->value)) {
        return ST_BAD_ARG;
    }
    snprintf(output, NOTE_TEXT, "%s", field->value);
    return ST_OK;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_RANGE: return "RANGE";
    case ST_STATE: return "STATE";
    case ST_EMPTY: return "EMPTY";
    default: return "UNKNOWN";
    }
}
