#include "common.h"

const char *st_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_READY: return "NOT_READY";
        case ST_PILOT_DOWN: return "PILOT_DOWN";
        case ST_SECTOR_CLEARED: return "SECTOR_CLEARED";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
    }
    return "BAD_ARG";
}

const char *pilot_state_text(PilotState state) {
    return state == PILOT_ACTIVE ? "ACTIVE" : "DOWN";
}

const char *sector_state_text(SectorState state) {
    return state == SECTOR_OPEN ? "OPEN" : "CLEARED";
}

void out_init(Output *output) {
    output->count = 0;
}

bool out_add(Output *output, const char *line) {
    if (output->count >= MAX_OUT_LINES) {
        return false;
    }
    size_t size = strlen(line);
    if (size >= MAX_OUTPUT_LEN) size = MAX_OUTPUT_LEN - 1;
    memcpy(output->items[output->count], line, size);
    output->items[output->count][size] = '\0';
    output->count += 1;
    return true;
}

static bool ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool id_character(char ch) {
    return ascii_letter(ch) || ascii_digit(ch) || ch == '_' || ch == '-';
}

StatusCode lex_split_line(const char *line, char *command, Fields *fields,
                          bool *blank) {
    fields->count = 0;
    *blank = false;
    size_t length = strlen(line);
    char *work = (char *)malloc(length + 1);
    if (work == NULL) return ST_BAD_ARG;
    memcpy(work, line, length + 1);
    char *cursor = work;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor == '\0' || *cursor == '#') {
        *blank = true;
        free(work);
        return ST_OK;
    }
    char *tokens[9];
    int token_count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        if (token_count >= 9) {
            free(work);
            return ST_SYNTAX;
        }
        tokens[token_count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
    }
    StatusCode status = ST_OK;
    command[0] = '\0';
    if (strlen(tokens[0]) >= 16) {
        status = ST_SYNTAX;
        goto cleanup;
    }
    for (size_t i = 0; tokens[0][i] != '\0'; ++i) {
        char ch = tokens[0][i];
        if (!ascii_letter(ch)) {
            status = ST_SYNTAX;
            goto cleanup;
        }
        command[i] = (char)toupper((unsigned char)ch);
    }
    command[strlen(tokens[0])] = '\0';
    for (int i = 1; i < token_count; ++i) {
        char *token = tokens[i];
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            status = ST_SYNTAX;
            goto cleanup;
        }
        *equals = '\0';
        char *key = token;
        const char *value = equals + 1;
        if (strlen(key) >= 16 || strlen(value) >= 64) {
            status = ST_SYNTAX;
            goto cleanup;
        }
        char lower[16];
        for (size_t j = 0; key[j] != '\0'; ++j) {
            if (!ascii_letter(key[j])) {
                status = ST_SYNTAX;
                goto cleanup;
            }
            lower[j] = (char)tolower((unsigned char)key[j]);
        }
        lower[strlen(key)] = '\0';
        for (int j = 0; j < fields->count; ++j) {
            if (strcmp(fields->items[j].key, lower) == 0) {
                status = ST_DUPLICATE;
                goto cleanup;
            }
        }
        Field *field = &fields->items[fields->count];
        strcpy(field->key, lower);
        strcpy(field->value, value);
        fields->count += 1;
    }
cleanup:
    free(work);
    return status;
}

StatusCode lex_parse_int(const char *value, int64_t low, int64_t high,
                         int64_t *result) {
    if (value == NULL || value[0] == '\0') return ST_BAD_ARG;
    size_t pos = (value[0] == '+' || value[0] == '-') ? 1 : 0;
    if (value[pos] == '\0') return ST_BAD_ARG;
    int64_t number = 0;
    for (size_t i = pos; value[i] != '\0'; ++i) {
        if (!ascii_digit(value[i])) return ST_BAD_ARG;
        int digit = value[i] - '0';
        if (number > (INT64_MAX - digit) / 10) return ST_BAD_ARG;
        number = number * 10 + digit;
    }
    if (value[0] == '-') number = -number;
    if (number < low || number > high) return ST_BAD_ARG;
    *result = number;
    return ST_OK;
}

StatusCode lex_parse_id(const char *value, char *result, size_t limit) {
    if (value == NULL || value[0] == '\0') return ST_BAD_ARG;
    size_t length = strlen(value);
    if (length > limit || length > MAX_ID) return ST_BAD_ARG;
    for (size_t i = 0; i < length; ++i) {
        if (!id_character(value[i])) return ST_BAD_ARG;
        result[i] = (char)tolower((unsigned char)value[i]);
    }
    result[length] = '\0';
    return ST_OK;
}

const Field *lex_field(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; ++i) {
        if (strcmp(fields->items[i].key, key) == 0) return &fields->items[i];
    }
    return NULL;
}

StatusCode lex_require_keys(const Fields *fields, const char *const *expected,
                            int expected_count) {
    if (fields->count != expected_count) return ST_BAD_ARG;
    for (int i = 0; i < expected_count; ++i) {
        if (lex_field(fields, expected[i]) == NULL) return ST_BAD_ARG;
    }
    return ST_OK;
}
