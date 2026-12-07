#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_DUP: return "DUP";
        case ST_BALANCE: return "BALANCE";
        case ST_STATE: return "STATE";
        case ST_OVERLAP: return "OVERLAP";
        case ST_EMPTY: return "EMPTY";
        case ST_LIMIT: return "LIMIT";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "OK";
    }
}

StatusCode lex_tokenize(const char *line, Tokens *tokens) {
    const char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
    if (*cursor == '\0') {
        tokens->blank = true;
        tokens->raw_count = 0;
        tokens->command[0] = '\0';
        return ST_OK;
    }
    tokens->blank = false;
    const char *begin = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
    size_t length = (size_t)(cursor - begin);
    if (length == 0 || length > 12) return ST_SYNTAX;
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)begin[i])) return ST_SYNTAX;
        tokens->command[i] = (char)toupper((unsigned char)begin[i]);
    }
    tokens->command[length] = '\0';
    tokens->raw_count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        begin = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        length = (size_t)(cursor - begin);
        if (length > MAX_TOKEN || tokens->raw_count >= MAX_ARGS) return ST_SYNTAX;
        memcpy(tokens->raw[tokens->raw_count], begin, length);
        tokens->raw[tokens->raw_count][length] = '\0';
        tokens->raw_count++;
    }
    return ST_OK;
}

const char *arg_get(const Args *args, const char *key) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) return args->values[i];
    }
    return NULL;
}

StatusCode lex_parse_args(const Tokens *tokens, Args *args) {
    args->count = 0;
    for (int i = 0; i < tokens->raw_count; ++i) {
        const char *token = tokens->raw[i];
        const char *equals = strchr(token, '=');
        if (equals == NULL || strlen(token) > MAX_TOKEN) return ST_SYNTAX;
        size_t key_length = (size_t)(equals - token);
        if (key_length == 0 || key_length > 15) return ST_SYNTAX;
        for (size_t j = 0; j < key_length; ++j) {
            if (token[j] < 'a' || token[j] > 'z') return ST_SYNTAX;
        }
        const char *value = equals + 1;
        if (*value == '\0') return ST_SYNTAX;
        for (int j = 0; j < args->count; ++j) {
            if (strncmp(args->keys[j], token, key_length) == 0 &&
                args->keys[j][key_length] == '\0') return ST_SYNTAX;
        }
        memcpy(args->keys[args->count], token, key_length);
        args->keys[args->count][key_length] = '\0';
        strcpy(args->values[args->count], value);
        args->count++;
    }
    return ST_OK;
}

StatusCode lex_require(const Args *args, const char *const *required, size_t required_count,
                       const char *const *optional, size_t optional_count) {
    for (int i = 0; i < args->count; ++i) {
        bool allowed = false;
        for (size_t j = 0; j < required_count; ++j) {
            if (strcmp(args->keys[i], required[j]) == 0) allowed = true;
        }
        for (size_t j = 0; j < optional_count; ++j) {
            if (strcmp(args->keys[i], optional[j]) == 0) allowed = true;
        }
        if (!allowed) return ST_BAD_ARG;
    }
    for (size_t i = 0; i < required_count; ++i) {
        if (arg_get(args, required[i]) == NULL) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_i64(const char *text, int64_t low, int64_t high, int64_t *value) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) return ST_BAD_ARG;
    int64_t parsed = 0;
    for (size_t i = 0; i < length; ++i) {
        if (text[i] < '0' || text[i] > '9') return ST_BAD_ARG;
        parsed = parsed * 10 + (int64_t)(text[i] - '0');
    }
    if (parsed < low || parsed > high) return ST_BAD_ARG;
    *value = parsed;
    return ST_OK;
}

bool lex_valid_text(const char *text, size_t maximum) {
    size_t length = strlen(text);
    if (length == 0 || length > maximum) return false;
    for (size_t i = 0; i < length; ++i) {
        const int ch = (unsigned char)text[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) return false;
    }
    return true;
}

StatusCode lex_text(const char *text, size_t maximum, char *output) {
    if (!lex_valid_text(text, maximum)) return ST_BAD_ARG;
    size_t length = strlen(text);
    memcpy(output, text, length);
    output[length] = '\0';
    return ST_OK;
}

static int64_t date_ordinal(int64_t year, int64_t month, int64_t day) {
    const int64_t y = year - (month <= 2 ? 1 : 0);
    const int64_t era = y / 400;
    const int64_t yoe = y - era * 400;
    const int64_t mp = month + (month > 2 ? -3 : 9);
    const int64_t doy = (153 * mp + 2) / 5 + day - 1;
    const int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

StatusCode lex_parse_date(const char *text, int64_t *ordinal) {
    if (strlen(text) != 8) return ST_BAD_ARG;
    for (size_t i = 0; i < 8; ++i) {
        if (text[i] < '0' || text[i] > '9') return ST_BAD_ARG;
    }
    const int64_t year = (int64_t)(text[0] - '0') * 1000 +
                         (int64_t)(text[1] - '0') * 100 +
                         (int64_t)(text[2] - '0') * 10 + (text[3] - '0');
    const int64_t month = (int64_t)(text[4] - '0') * 10 + (text[5] - '0');
    const int64_t day = (int64_t)(text[6] - '0') * 10 + (text[7] - '0');
    if (year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1) {
        return ST_BAD_ARG;
    }
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const int64_t limits[12] = {31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (day > limits[month - 1]) return ST_BAD_ARG;
    *ordinal = date_ordinal(year, month, day);
    return ST_OK;
}
