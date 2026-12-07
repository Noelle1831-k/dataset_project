#include "common.h"

static bool lex_is_key(const char *text) {
    size_t len = strlen(text);
    size_t index = 0;
    if (len < 1 || len > DOM_KEY_MAX) {
        return false;
    }
    for (index = 0; index < len; index += 1) {
        if (text[index] < 'a' || text[index] > 'z') {
            return false;
        }
    }
    return true;
}

const char *status_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOTFOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_DUP:
            return "DUP";
        case ST_RANGE:
            return "RANGE";
        default:
            return "OK";
    }
}

void out_err(StatusCode code) {
    printf("ERR %s\n", status_name(code));
}

StatusCode lex_tokenize(const char *line, Parsed *out) {
    const char *starts[DOM_MAX_TOKENS + 1];
    size_t lengths[DOM_MAX_TOKENS + 1];
    int count = 0;
    int token = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        const char *start = NULL;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (count > DOM_MAX_TOKENS) {
            return ST_SYNTAX;
        }
        starts[count] = start;
        lengths[count] = (size_t)(cursor - start);
        count += 1;
    }
    if (count == 0 || count - 1 > DOM_MAX_FIELDS) {
        return ST_SYNTAX;
    }
    {
        size_t command_len = lengths[0] > 15 ? 15 : lengths[0];
        size_t index = 0;
        for (index = 0; index < command_len; index += 1) {
            out->command[index] = (char)toupper((unsigned char)starts[0][index]);
        }
        out->command[command_len] = '\0';
    }
    out->fields.count = 0;
    for (token = 1; token < count; token += 1) {
        const char *piece = starts[token];
        size_t piece_len = lengths[token];
        const char *eq = memchr(piece, '=', piece_len);
        char key[16];
        char value[40];
        size_t key_len = 0;
        size_t value_len = 0;
        Field *slot = NULL;
        int prior = 0;
        if (eq == NULL || memchr(eq + 1, '=', piece_len - (size_t)(eq - piece) - 1) != NULL) {
            return ST_SYNTAX;
        }
        key_len = (size_t)(eq - piece);
        value_len = piece_len - key_len - 1;
        if (key_len > 15 || value_len < 1 || value_len > 39) {
            return ST_SYNTAX;
        }
        memcpy(key, piece, key_len);
        key[key_len] = '\0';
        memcpy(value, eq + 1, value_len);
        value[value_len] = '\0';
        if (!lex_is_key(key)) {
            return ST_SYNTAX;
        }
        for (prior = 0; prior < out->fields.count; prior += 1) {
            if (strcmp(out->fields.items[prior].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        slot = &out->fields.items[out->fields.count];
        memcpy(slot->key, key, key_len + 1);
        memcpy(slot->value, value, value_len + 1);
        out->fields.count += 1;
    }
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out) {
    size_t len = strlen(text);
    size_t index = 0;
    if (len < 1 || len > DOM_MAX_ID) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < len; index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, len + 1);
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t *out) {
    size_t len = strlen(text);
    size_t index = 0;
    int64_t value = 0;
    if (len < 1 || len > 9) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < len; index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    if (len > 1 && text[0] == '0') {
        return ST_BAD_ARG;
    }
    for (index = 0; index < len; index += 1) {
        value = value * 10 + (int64_t)(text[index] - '0');
    }
    *out = value;
    return ST_OK;
}

const char *lex_field(const Fields *fields, const char *key) {
    int index = 0;
    for (index = 0; index < fields->count; index += 1) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_check_shape(const Fields *fields, const char *const *allowed, int allowed_n,
                           const char *const *required, int required_n) {
    int index = 0;
    int probe = 0;
    for (index = 0; index < fields->count; index += 1) {
        bool known = false;
        for (probe = 0; probe < allowed_n; probe += 1) {
            if (strcmp(fields->items[index].key, allowed[probe]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    for (probe = 0; probe < required_n; probe += 1) {
        bool found = false;
        for (index = 0; index < fields->count; index += 1) {
            if (strcmp(fields->items[index].key, required[probe]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
