#include "common.h"

int lex_split(char *line, char *tokens[], int cap) {
    char *token;
    int count = 0;
    for (token = strtok(line, " \t\r\n"); token != NULL;
         token = strtok(NULL, " \t\r\n")) {
        if (count >= cap) {
            return cap + 1;
        }
        tokens[count++] = token;
    }
    return count;
}

void lex_upper(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

int lex_equal_ci(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return 0;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

StatusCode lex_parse_id(const char *text, char out[MAX_ID + 1]) {
    size_t i;
    size_t length = strlen(text);
    if (length < 1 || length > MAX_ID) { return ST_BAD_ARG; }
    for (i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') { return ST_BAD_ARG; }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_parse_u64(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    size_t i;
    if (*text == '\0') { return ST_BAD_ARG; }
    for (i = 0; text[i] != '\0'; i++) {
        int digit;
        if (!isdigit((unsigned char)text[i])) { return ST_BAD_ARG; }
        digit = text[i] - '0';
        if (value > (INT64_MAX - digit) / 10) { return ST_RANGE; }
        value = value * 10 + digit;
    }
    if (value < low || value > high) { return ST_RANGE; }
    *out = value;
    return ST_OK;
}

static StatusCode split_pair(char *token, char **key, char **value) {
    char *eq = strchr(token, '=');
    if (eq == NULL) { return ST_SYNTAX; }
    *eq = '\0';
    *key = token;
    *value = eq + 1;
    if (strchr(*value, '=') != NULL) { return ST_SYNTAX; }
    if (**key == '\0' || **value == '\0') { return ST_BAD_ARG; }
    return ST_OK;
}

StatusCode lex_decode_update(char *tokens[], int count, UpdateSpec *out) {
    int i;
    out->count = 0;
    if (count < 1 || count > 4) { return ST_BAD_ARG; }
    for (i = 0; i < count; i++) {
        char *key;
        char *value;
        StatusCode code = split_pair(tokens[i], &key, &value);
        UpdateField field;
        int duplicate = 0;
        int prior;
        int64_t number;
        if (code != ST_OK) {
            return code;
        }
        if (strcmp(key, "placed") == 0) {
            field = UF_PLACED;
        } else if (strcmp(key, "moves") == 0) {
            field = UF_MOVES;
        } else if (strcmp(key, "elapsed") == 0) {
            field = UF_ELAPSED;
        } else if (strcmp(key, "hints") == 0) {
            field = UF_HINTS;
        } else {
            return ST_BAD_ARG;
        }
        code = lex_parse_u64(value, 0, 1000000000, &number);
        if (code != ST_OK) {
            return code;
        }
        for (prior = 0; prior < out->count; prior++) {
            if (out->pairs[prior].field == field) { duplicate = 1; }
        }
        if (duplicate) { return ST_BAD_ARG; }
        out->pairs[out->count].field = field;
        out->pairs[out->count].value = number;
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_decode_filter(char *tokens[], int count, FilterSpec *out) {
    int i;
    memset(out, 0, sizeof(*out));
    out->min_pieces = 4;
    out->max_pieces = 1000;
    for (i = 0; i < count; i++) {
        char *key;
        char *value;
        StatusCode code = split_pair(tokens[i], &key, &value);
        int64_t number;
        if (code != ST_OK) {
            return code;
        }
        if (strcmp(key, "difficulty") == 0) {
            if (out->has_difficulty) return ST_BAD_ARG;
            code = lex_parse_u64(value, 1, 5, &number);
            if (code != ST_OK) return code;
            out->has_difficulty = 1;
            out->difficulty = (int)number;
        } else if (strcmp(key, "status") == 0) {
            if (out->has_status) return ST_BAD_ARG;
            if (lex_equal_ci(value, "active")) {
                out->status = 0;
            } else if (lex_equal_ci(value, "complete")) {
                out->status = 1;
            } else {
                return ST_BAD_ARG;
            }
            out->has_status = 1;
        } else if (strcmp(key, "min_pieces") == 0) {
            if (out->has_min) return ST_BAD_ARG;
            code = lex_parse_u64(value, 4, 1000, &number);
            if (code != ST_OK) return code;
            out->has_min = 1;
            out->min_pieces = number;
        } else if (strcmp(key, "max_pieces") == 0) {
            if (out->has_max) return ST_BAD_ARG;
            code = lex_parse_u64(value, 4, 1000, &number);
            if (code != ST_OK) return code;
            out->has_max = 1;
            out->max_pieces = number;
        } else {
            return ST_BAD_ARG;
        }
    }
    if (out->min_pieces > out->max_pieces) { return ST_RANGE; }
    return ST_OK;
}

StatusCode lex_decode_top(char *tokens[], int count, int64_t *out) {
    char *key;
    char *value;
    StatusCode code;
    if (count != 1) { return ST_SYNTAX; }
    code = split_pair(tokens[0], &key, &value);
    if (code != ST_OK) {
        return code;
    }
    if (strcmp(key, "top") != 0) { return ST_BAD_ARG; }
    return lex_parse_u64(value, 1, 100, out);
}

const char *lex_status_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "OK";
    }
}
