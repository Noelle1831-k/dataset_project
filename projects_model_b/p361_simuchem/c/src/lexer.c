#include "common.h"

static bool lex_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

static bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX || !lex_alnum(text[0])) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!lex_alnum(text[index]) && text[index] != '_') {
            return false;
        }
    }
    return true;
}

static bool lex_int_text(const char *text) {
    size_t index = (text[0] == '-') ? 1 : 0;
    if (text[index] == '\0') {
        return false;
    }
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return true;
}

static StatusCode lex_parse_int_text(const char *text, int *out) {
    if (!lex_int_text(text)) {
        return ST_SYNTAX;
    }
    i64 value = 0;
    size_t index = (text[0] == '-') ? 1 : 0;
    for (; text[index] != '\0'; ++index) {
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000LL) {
            return ST_RANGE;
        }
    }
    if (text[0] == '-') {
        value = -value;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode lex_tokenize(const char *line, Request *request) {
    char token[96];
    size_t position = 0;
    bool first = true;
    request->field_count = 0;
    while (line[position] != '\0') {
        while (isspace((unsigned char)line[position])) {
            position += 1;
        }
        if (line[position] == '\0') {
            break;
        }
        size_t length = 0;
        while (line[position] != '\0' &&
               !isspace((unsigned char)line[position])) {
            if (length + 1 >= sizeof(token)) {
                return ST_SYNTAX;
            }
            token[length++] = line[position++];
        }
        token[length] = '\0';
        if (first) {
            if (length == 0 || length >= sizeof(request->command)) {
                return ST_SYNTAX;
            }
            for (size_t index = 0; index < length; ++index) {
                request->command[index] =
                    (char)toupper((unsigned char)token[index]);
            }
            request->command[length] = '\0';
            first = false;
            continue;
        }
        if (request->field_count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (strlen(token) >= FIELD_KEY_MAX ||
            strlen(equals + 1) >= FIELD_VALUE_MAX) {
            return ST_SYNTAX;
        }
        Field *field = &request->fields[request->field_count];
        size_t key_length = strlen(token);
        for (size_t index = 0; index < key_length; ++index) {
            field->key[index] = (char)tolower((unsigned char)token[index]);
        }
        field->key[key_length] = '\0';
        strcpy(field->value, equals + 1);
        for (int index = 0; index < request->field_count; ++index) {
            if (strcmp(request->fields[index].key, field->key) == 0) {
                return ST_SYNTAX;
            }
        }
        request->field_count += 1;
    }
    return first ? ST_EMPTY : ST_OK;
}

const char *lex_field(const Request *request, const char *key) {
    for (int index = 0; index < request->field_count; ++index) {
        if (strcmp(request->fields[index].key, key) == 0) {
            return request->fields[index].value;
        }
    }
    return NULL;
}

StatusCode lex_int_req(const Request *request, const char *key, int low,
                       int high, int *out) {
    const char *text = lex_field(request, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    StatusCode status = lex_parse_int_text(text, out);
    if (status != ST_OK) {
        return status;
    }
    if (*out < low || *out > high) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode lex_int_opt(const Request *request, const char *key, int low,
                       int high, int fallback, int *out) {
    if (lex_field(request, key) == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_int_req(request, key, low, high, out);
}

StatusCode lex_id(const Request *request, char *out) {
    const char *text = lex_field(request, "id");
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(text)) {
        return ST_SYNTAX;
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_require_keys(const Request *request, const char *const *allowed,
                            int allowed_count) {
    for (int index = 0; index < request->field_count; ++index) {
        bool known = false;
        for (int candidate = 0; candidate < allowed_count; ++candidate) {
            if (strcmp(request->fields[index].key, allowed[candidate]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_mode(const Request *request, const char *const *allowed,
                    int allowed_count, char *out) {
    const char *mode = lex_field(request, "mode");
    if (mode == NULL) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < allowed_count; ++index) {
        if (strcmp(mode, allowed[index]) == 0) {
            strcpy(out, mode);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
