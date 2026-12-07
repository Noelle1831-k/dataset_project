#include "common.h"

const char *const LEX_ID_ALPHABET = "abcdefghijklmnopqrstuvwxyz0123456789_-";
const char *const LEX_WORD_ALPHABET =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

static bool is_sep(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static StatusCode set_error(const char **err, const char *code) {
    *err = code;
    return ST_BAD_ARG;
}

static int count_tokens(const char *line) {
    int total = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_sep(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        total++;
        while (*cursor != '\0' && !is_sep(*cursor)) {
            cursor++;
        }
    }
    return total;
}

StatusCode lex_tokenize(const char *line, ParsedLine *out, const char **err) {
    int words = count_tokens(line);
    if (words == 0 || words > MAX_FIELDS + 1) {
        return set_error(err, "SYNTAX");
    }
    out->count = 0;
    int index = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_sep(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !is_sep(*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (index == 0) {
            if (length > 16) {
                return set_error(err, "UNKNOWN_CMD");
            }
            for (size_t pos = 0; pos < length; pos++) {
                if (!isalpha((unsigned char)start[pos])) {
                    return set_error(err, "UNKNOWN_CMD");
                }
                out->command[pos] = (char)toupper((unsigned char)start[pos]);
            }
            out->command[length] = '\0';
        } else {
            const char *equal = memchr(start, '=', length);
            if (equal == NULL) {
                return set_error(err, "SYNTAX");
            }
            size_t key_len = (size_t)(equal - start);
            const char *value_start = equal + 1;
            size_t value_len = length - key_len - 1;
            if (memchr(value_start, '=', value_len) != NULL) {
                return set_error(err, "SYNTAX");
            }
            if (key_len == 0 || value_len == 0 || key_len > 24 || value_len > 64) {
                return set_error(err, "SYNTAX");
            }
            Field *field = &out->fields[out->count];
            for (size_t pos = 0; pos < key_len; pos++) {
                field->key[pos] = (char)tolower((unsigned char)start[pos]);
            }
            field->key[key_len] = '\0';
            memcpy(field->value, value_start, value_len);
            field->value[value_len] = '\0';
            out->count++;
        }
        index++;
    }
    return ST_OK;
}

StatusCode lex_field_map(const ParsedLine *line, FieldMap *out, const char **err) {
    out->count = 0;
    for (int index = 0; index < line->count; index++) {
        for (int prior = 0; prior < out->count; prior++) {
            if (strcmp(out->items[prior].key, line->fields[index].key) == 0) {
                return set_error(err, "DUP_KEY");
            }
        }
        out->items[out->count] = line->fields[index];
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t *out, const char **err) {
    size_t length = strlen(text);
    size_t start = 0;
    bool negative = false;
    if (length > 0 && (text[0] == '-' || text[0] == '+')) {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= length) {
        return set_error(err, "TYPE");
    }
    for (size_t pos = start; pos < length; pos++) {
        if (!isdigit((unsigned char)text[pos])) {
            return set_error(err, "TYPE");
        }
    }
    if (length - start > 12) {
        return set_error(err, "RANGE");
    }
    int64_t value = 0;
    for (size_t pos = start; pos < length; pos++) {
        value = value * 10 + (int64_t)(text[pos] - '0');
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_parse_range(const char *text, int64_t low, int64_t high, int64_t *out, const char **err) {
    int64_t value = 0;
    StatusCode status = lex_parse_int(text, &value, err);
    if (status != ST_OK) {
        return status;
    }
    if (value < low || value > high) {
        return set_error(err, "RANGE");
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_word(const char *text, size_t low, size_t high, const char *alphabet,
                          const char *code, char *out, size_t cap, const char **err) {
    size_t length = strlen(text);
    if (length == 0 || length < low || length > high) {
        return set_error(err, code);
    }
    for (size_t pos = 0; pos < length; pos++) {
        if (strchr(alphabet, text[pos]) == NULL) {
            return set_error(err, code);
        }
    }
    if (cap < length + 1) {
        return set_error(err, code);
    }
    memcpy(out, text, length);
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_parse_choice(const char *text, const char *const *choices, int n,
                            const char *code, char *out, size_t cap, const char **err) {
    size_t length = strlen(text);
    if (length == 0 || cap < length + 1) {
        return set_error(err, code);
    }
    char lowered[VALUE_CAP];
    for (size_t pos = 0; pos < length; pos++) {
        lowered[pos] = (char)tolower((unsigned char)text[pos]);
    }
    lowered[length] = '\0';
    for (int index = 0; index < n; index++) {
        if (strcmp(lowered, choices[index]) == 0) {
            memcpy(out, lowered, length);
            out[length] = '\0';
            return ST_OK;
        }
    }
    return set_error(err, code);
}
