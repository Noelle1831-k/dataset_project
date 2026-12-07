#include "common.h"

static bool lex_is_lower(char ch) {
    return ch >= 'a' && ch <= 'z';
}

static bool lex_is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool lex_valid_key(const char *text) {
    size_t index;
    if (text[0] == '\0' || !lex_is_lower(text[0])) {
        return false;
    }
    for (index = 0; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (!lex_is_lower(ch) && !lex_is_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool lex_valid_raw(const char *text) {
    size_t index;
    if (text[0] == '\0') {
        return false;
    }
    for (index = 0; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (!lex_is_lower(ch) && !lex_is_digit(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

const char *lex_status_text(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_DUPLICATE_ID:
        return "DUPLICATE_ID";
    case ST_CAPACITY:
        return "CAPACITY";
    case ST_ROLLBACK_EMPTY:
        return "ROLLBACK_EMPTY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_NO_INIT:
        return "NO_INIT";
    case ST_UNKNOWN_CMD:
        return "UNKNOWN_CMD";
    default:
        return "BAD_ARG";
    }
}

int lex_split(const char *line, char tokens[][DRC_TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        size_t length = 0;
        while (isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            if (length >= DRC_TOKEN_MAX - 1) {
                return -1;
            }
            tokens[count][length] = line[pos];
            length += 1;
            pos += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

void lex_parse_fields(const char tokens[][DRC_TOKEN_MAX], int token_count, ParseResult *result) {
    int index;
    result->ok = false;
    result->error = ST_SYNTAX;
    result->fields.count = 0;
    for (index = 0; index < token_count; index += 1) {
        const char *token = tokens[index];
        const char *eq = strchr(token, '=');
        char key[DRC_KEY_MAX];
        char raw[DRC_RAW_MAX];
        size_t key_len;
        size_t raw_len;
        int field_index;
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            return;
        }
        key_len = (size_t)(eq - token);
        raw_len = strlen(eq + 1);
        if (key_len == 0 || key_len >= DRC_KEY_MAX || raw_len == 0 || raw_len >= DRC_RAW_MAX) {
            return;
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        memcpy(raw, eq + 1, raw_len);
        raw[raw_len] = '\0';
        if (!lex_valid_key(key) || !lex_valid_raw(raw)) {
            return;
        }
        for (field_index = 0; field_index < result->fields.count; field_index += 1) {
            if (strcmp(result->fields.items[field_index].key, key) == 0) {
                return;
            }
        }
        if (result->fields.count >= DRC_MAX_FIELDS) {
            return;
        }
        strcpy(result->fields.items[result->fields.count].key, key);
        strcpy(result->fields.items[result->fields.count].raw, raw);
        result->fields.count += 1;
    }
    result->ok = true;
    result->error = ST_OK;
}

bool lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    size_t length = strlen(raw);
    size_t index;
    if (length == 0 || length > 9) {
        return false;
    }
    for (index = 0; index < length; index += 1) {
        if (!lex_is_digit(raw[index])) {
            return false;
        }
        value = value * 10 + (int64_t)(raw[index] - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_id(const char *raw, char *out, size_t out_size) {
    size_t length = strlen(raw);
    size_t index;
    if (length == 0 || length > 8 || length + 1 > out_size) {
        return false;
    }
    for (index = 0; index < length; index += 1) {
        char ch = raw[index];
        if (!lex_is_lower(ch) && !lex_is_digit(ch) && ch != '_') {
            return false;
        }
    }
    strcpy(out, raw);
    return true;
}

const char *lex_field(const FieldSet *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; index += 1) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].raw;
        }
    }
    return NULL;
}

bool lex_exact_keys(const FieldSet *fields,
                    const char *const *required, int required_count,
                    const char *const *optional, int optional_count,
                    StatusCode *error) {
    int index;
    int inner;
    for (index = 0; index < required_count; index += 1) {
        if (lex_field(fields, required[index]) == NULL) {
            *error = ST_SYNTAX;
            return false;
        }
    }
    for (index = 0; index < fields->count; index += 1) {
        bool allowed = false;
        for (inner = 0; inner < required_count; inner += 1) {
            if (strcmp(fields->items[index].key, required[inner]) == 0) {
                allowed = true;
            }
        }
        for (inner = 0; inner < optional_count; inner += 1) {
            if (strcmp(fields->items[index].key, optional[inner]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            *error = ST_SYNTAX;
            return false;
        }
    }
    return true;
}
