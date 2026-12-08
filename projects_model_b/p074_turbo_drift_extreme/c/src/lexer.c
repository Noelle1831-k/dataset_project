#include "common.h"

static void lower_copy(char *output, size_t capacity, const char *source) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < capacity) {
        char ch = source[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        output[index] = ch;
        index++;
    }
    output[index] = '\0';
}

static StatusCode decode_field(char *token, LexRequest *request) {
    char *equals = strchr(token, '=');
    size_t key_length;
    size_t value_length;
    if (equals == NULL || equals == token || equals[1] == '\0') {
        return ST_BAD_ARG;
    }
    if (request->fields.count >= LEX_MAX_FIELDS) {
        return ST_BAD_ARG;
    }
    key_length = (size_t)(equals - token);
    value_length = strlen(equals + 1);
    if (key_length >= sizeof(request->fields.items[0].key) ||
        value_length >= sizeof(request->fields.items[0].value)) {
        return ST_BAD_ARG;
    }
    snprintf(request->fields.items[request->fields.count].value,
             sizeof(request->fields.items[0].value), "%s", equals + 1);
    token[key_length] = '\0';
    lower_copy(request->fields.items[request->fields.count].key,
               sizeof(request->fields.items[0].key), token);
    for (int index = 0; index < request->fields.count; index++) {
        if (strcmp(request->fields.items[index].key,
                   request->fields.items[request->fields.count].key) == 0) {
            return ST_BAD_ARG;
        }
    }
    request->fields.count++;
    return ST_OK;
}

StatusCode lex_parse_request(const char *line, LexRequest *request, bool *blank) {
    char work[LEX_MAX_LINE];
    size_t length = strlen(line);
    size_t position = 0;
    bool first = true;
    memset(request, 0, sizeof(*request));
    *blank = true;
    if (length >= sizeof(work)) {
        return ST_BAD_ARG;
    }
    snprintf(work, sizeof(work), "%s", line);
    while (position < length) {
        char token[LEX_MAX_TOKEN];
        size_t start;
        size_t token_length;
        while (position < length && isspace((unsigned char)work[position])) {
            position++;
        }
        if (position >= length) {
            break;
        }
        start = position;
        while (position < length && !isspace((unsigned char)work[position])) {
            position++;
        }
        token_length = position - start;
        if (token_length >= sizeof(token)) {
            return ST_BAD_ARG;
        }
        memcpy(token, work + start, token_length);
        token[token_length] = '\0';
        *blank = false;
        if (first) {
            size_t index;
            if (token_length >= sizeof(request->command)) {
                return ST_BAD_ARG;
            }
            for (index = 0; index <= token_length; index++) {
                char ch = token[index];
                if (ch >= 'a' && ch <= 'z') {
                    ch = (char)(ch - 'a' + 'A');
                }
                request->command[index] = ch;
            }
            first = false;
        } else {
            StatusCode status = decode_field(token, request);
            if (status != ST_OK) {
                return status;
            }
        }
    }
    return ST_OK;
}

const char *lex_field(const LexFields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

bool lex_is_ident(const char *value) {
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    if (length < 1 || length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = value[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool lex_parse_i64(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    bool negative = false;
    int64_t number = 0;
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (raw[index] == '\0') {
        return false;
    }
    for (; raw[index] != '\0'; index++) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (int64_t)(ch - '0');
        if (number > INT64_C(1000000000000)) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    *out = number;
    return true;
}

bool lex_require(const LexFields *fields, const char *const *required, int required_count,
                 const char *const *optional, int optional_count) {
    for (int index = 0; index < fields->count; index++) {
        bool allowed = false;
        for (int check = 0; check < required_count; check++) {
            if (strcmp(fields->items[index].key, required[check]) == 0) {
                allowed = true;
            }
        }
        for (int check = 0; check < optional_count; check++) {
            if (strcmp(fields->items[index].key, optional[check]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    for (int check = 0; check < required_count; check++) {
        if (lex_field(fields, required[check]) == NULL) {
            return false;
        }
    }
    return true;
}
