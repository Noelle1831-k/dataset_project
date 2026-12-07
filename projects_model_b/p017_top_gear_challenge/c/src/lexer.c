#include "common.h"

const char *lex_status_name(StatusCode code) {
    switch (code) {
        case ST_OK:
            return "OK";
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOTFOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_RANGE:
            return "RANGE";
        case ST_STATE:
            return "STATE";
        case ST_DUP:
            return "DUP";
        case ST_FUEL:
            return "FUEL";
        case ST_WORN:
            return "WORN";
        case ST_UNKNOWN:
            return "UNKNOWN";
        default:
            return "SYNTAX";
    }
}

StatusCode lex_tokenize(const char *line, char (*tokens)[TOKEN_LEN], int *out_count) {
    size_t length = strlen(line);
    size_t begin = 0;
    size_t end = length;
    int count = 0;
    *out_count = 0;
    if (length > MAX_LINE) {
        return ST_SYNTAX;
    }
    while (begin < end && isspace((unsigned char)line[begin]) != 0) {
        begin += 1;
    }
    while (end > begin && isspace((unsigned char)line[end - 1]) != 0) {
        end -= 1;
    }
    if (begin == end || line[begin] == '#') {
        return ST_OK;
    }
    while (begin < end) {
        size_t start = begin;
        size_t span = 0;
        while (begin < end && isspace((unsigned char)line[begin]) != 0) {
            begin += 1;
        }
        if (begin >= end) {
            break;
        }
        start = begin;
        while (begin < end && isspace((unsigned char)line[begin]) == 0) {
            begin += 1;
        }
        span = begin - start;
        if (span >= TOKEN_LEN) {
            return ST_SYNTAX;
        }
        if (count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        memcpy(tokens[count], line + start, span);
        tokens[count][span] = '\0';
        count += 1;
    }
    if (count > MAX_FIELDS) {
        return ST_SYNTAX;
    }
    *out_count = count;
    return ST_OK;
}

StatusCode lex_command(char (*tokens)[TOKEN_LEN], int count, char *out, size_t cap) {
    size_t length;
    size_t i;
    if (count < 1) {
        return ST_SYNTAX;
    }
    length = strlen(tokens[0]);
    if (length == 0 || length > 12 || length >= cap) {
        return ST_SYNTAX;
    }
    for (i = 0; i < length; i += 1) {
        char ch = (char)toupper((unsigned char)tokens[0][i]);
        if (isalpha((unsigned char)ch) == 0) {
            return ST_SYNTAX;
        }
        out[i] = ch;
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_fields(char (*tokens)[TOKEN_LEN], int count, FieldMap *map) {
    int i;
    map->count = 0;
    for (i = 1; i < count; i += 1) {
        char *token = tokens[i];
        char *equal = strchr(token, '=');
        size_t key_len;
        size_t value_len;
        size_t j;
        if (equal == NULL) {
            return ST_SYNTAX;
        }
        key_len = (size_t)(equal - token);
        if (key_len == 0 || key_len >= KEY_LEN || equal[1] == '\0') {
            return ST_SYNTAX;
        }
        value_len = strlen(equal + 1);
        if (value_len >= VALUE_LEN) {
            return ST_SYNTAX;
        }
        if (token[0] == '=') {
            return ST_SYNTAX;
        }
        for (j = 0; j < key_len; j += 1) {
            char ch = (char)tolower((unsigned char)token[j]);
            if (isalpha((unsigned char)ch) == 0) {
                return ST_SYNTAX;
            }
            map->items[map->count].key[j] = ch;
        }
        map->items[map->count].key[key_len] = '\0';
        for (j = 0; j < (size_t)map->count; j += 1) {
            if (strcmp(map->items[j].key, map->items[map->count].key) == 0) {
                return ST_SYNTAX;
            }
        }
        memcpy(map->items[map->count].value, equal + 1, value_len + 1);
        map->count += 1;
    }
    return ST_OK;
}

const char *lex_field(const FieldMap *map, const char *key) {
    int i;
    for (i = 0; i < map->count; i += 1) {
        if (strcmp(map->items[i].key, key) == 0) {
            return map->items[i].value;
        }
    }
    return NULL;
}

static StatusCode copy_lower(const char *src, char *out, size_t cap) {
    size_t length = strlen(src);
    size_t i;
    if (length >= cap) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < length; i += 1) {
        out[i] = (char)tolower((unsigned char)src[i]);
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_reject_unknown(const FieldMap *map, const char *const *allowed,
                              int allowed_count) {
    int i;
    int j;
    for (i = 0; i < map->count; i += 1) {
        bool known = false;
        for (j = 0; j < allowed_count; j += 1) {
            if (strcmp(map->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_require(const FieldMap *map, const char *const *keys, int key_count) {
    int i;
    for (i = 0; i < key_count; i += 1) {
        if (lex_field(map, keys[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_int(const FieldMap *map, const char *key, int64_t low,
                         int64_t high, int64_t *out) {
    const char *raw = lex_field(map, key);
    size_t start = 0;
    size_t i;
    bool negative = false;
    uint64_t magnitude = 0;
    int64_t value = 0;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        start = 1;
    }
    if (raw[start] == '\0') {
        return ST_BAD_ARG;
    }
    for (i = start; raw[i] != '\0'; i += 1) {
        if (isdigit((unsigned char)raw[i]) == 0) {
            return ST_BAD_ARG;
        }
    }
    for (i = start; raw[i] != '\0'; i += 1) {
        uint64_t digit = (uint64_t)(raw[i] - '0');
        if (magnitude > ((uint64_t)LLONG_MAX - digit) / 10) {
            return ST_RANGE;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = (int64_t)magnitude;
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_int_or(const FieldMap *map, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out) {
    if (lex_field(map, key) == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_decode_int(map, key, low, high, out);
}

StatusCode lex_decode_word(const FieldMap *map, const char *key, size_t low,
                          size_t high, char *out, size_t cap) {
    const char *raw = lex_field(map, key);
    size_t length;
    size_t i;
    StatusCode status;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    status = copy_lower(raw, out, cap);
    if (status != ST_OK) {
        return status;
    }
    length = strlen(out);
    if (length < low || length > high) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < length; i += 1) {
        if (isalpha((unsigned char)out[i]) == 0) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_word_or(const FieldMap *map, const char *key, size_t low,
                             size_t high, const char *fallback, char *out, size_t cap) {
    size_t i;
    size_t length;
    if (lex_field(map, key) == NULL) {
        length = strlen(fallback);
        if (length >= cap) {
            return ST_BAD_ARG;
        }
        for (i = 0; i < length; i += 1) {
            out[i] = fallback[i];
        }
        out[length] = '\0';
        return ST_OK;
    }
    return lex_decode_word(map, key, low, high, out, cap);
}

StatusCode lex_decode_id(const FieldMap *map, const char *key, size_t low, size_t high,
                        char *out, size_t cap) {
    const char *raw = lex_field(map, key);
    size_t length;
    size_t i;
    StatusCode status;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    status = copy_lower(raw, out, cap);
    if (status != ST_OK) {
        return status;
    }
    length = strlen(out);
    if (length < low || length > high) {
        return ST_BAD_ARG;
    }
    if (isalpha((unsigned char)out[0]) == 0) {
        return ST_BAD_ARG;
    }
    for (i = 1; i < length; i += 1) {
        if (isalnum((unsigned char)out[i]) == 0) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_choice(const FieldMap *map, const char *key,
                            const char *const *allowed, int allowed_count,
                            const char *fallback, char *out, size_t cap) {
    const char *raw = lex_field(map, key);
    char lowered[VALUE_LEN];
    size_t length;
    size_t i;
    int j;
    StatusCode status;
    if (raw == NULL) {
        length = strlen(fallback);
        if (length >= cap) {
            return ST_BAD_ARG;
        }
        for (i = 0; i < length; i += 1) {
            out[i] = fallback[i];
        }
        out[length] = '\0';
        return ST_OK;
    }
    status = copy_lower(raw, lowered, sizeof(lowered));
    if (status != ST_OK) {
        return status;
    }
    for (j = 0; j < allowed_count; j += 1) {
        if (strcmp(lowered, allowed[j]) == 0) {
            length = strlen(lowered);
            if (length >= cap) {
                return ST_BAD_ARG;
            }
            memcpy(out, lowered, length + 1);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
