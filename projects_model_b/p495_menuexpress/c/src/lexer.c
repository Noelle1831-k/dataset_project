#include "common.h"

static int id_text(const char *text, size_t max_length) {
    size_t length;
    size_t index;
    if (text == NULL) {
        return 0;
    }
    length = strlen(text);
    if (length == 0 || length > max_length) {
        return 0;
    }
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

void lex_parse(const char *raw, Line *line) {
    char work[ME_LINE_MAX];
    char *token;
    int part_count = 0;
    memset(line, 0, sizeof(*line));
    if (raw == NULL || strlen(raw) >= sizeof(work)) {
        line->syntax = 1;
        return;
    }
    strcpy(work, raw);
    token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        line->empty = 1;
        return;
    }
    while (token != NULL) {
        part_count += 1;
        if (part_count > ME_MAX_PAIRS) {
            line->syntax = 1;
            return;
        }
        if (part_count == 1) {
            size_t index;
            if (strlen(token) >= ME_COMMAND_MAX) {
                line->syntax = 1;
                return;
            }
            for (index = 0; token[index] != '\0'; ++index) {
                line->command[index] = (char)toupper((unsigned char)token[index]);
            }
            line->command[index] = '\0';
        } else {
            char *equals = strchr(token, '=');
            Pair *pair = &line->pairs[line->pair_count];
            size_t index;
            if (equals == NULL || strchr(equals + 1, '=') != NULL
                || equals == token || equals[1] == '\0') {
                line->syntax = 1;
                return;
            }
            if ((size_t)(equals - token) >= ME_KEY_MAX
                || strlen(equals + 1) >= ME_VALUE_MAX) {
                line->syntax = 1;
                return;
            }
            for (index = 0; index < (size_t)(equals - token); ++index) {
                pair->key[index] = (char)tolower((unsigned char)token[index]);
            }
            pair->key[index] = '\0';
            strcpy(pair->value, equals + 1);
            for (index = 0; index < (size_t)line->pair_count; ++index) {
                if (strcmp(line->pairs[index].key, pair->key) == 0) {
                    line->syntax = 1;
                    return;
                }
            }
            line->pair_count += 1;
        }
        token = strtok(NULL, " \t\r\n\v\f");
    }
}

const char *lex_value(const Line *line, const char *key) {
    int index;
    for (index = 0; index < line->pair_count; ++index) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return line->pairs[index].value;
        }
    }
    return NULL;
}

StatusCode lex_schema(const Line *line, const char *const *required, int required_count,
                      const char *const *optional, int optional_count) {
    int index;
    int key_index;
    for (key_index = 0; key_index < line->pair_count; ++key_index) {
        int allowed = 0;
        for (index = 0; index < required_count; ++index) {
            if (strcmp(line->pairs[key_index].key, required[index]) == 0) {
                allowed = 1;
            }
        }
        for (index = 0; index < optional_count; ++index) {
            if (strcmp(line->pairs[key_index].key, optional[index]) == 0) {
                allowed = 1;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < required_count; ++index) {
        if (lex_value(line, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    size_t length;
    size_t index;
    int64_t parsed;
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    length = strlen(text);
    if (length == 0 || length > 9) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    parsed = strtoll(text, NULL, 10);
    if (parsed < low || parsed > high) {
        return ST_BAD_ARG;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_id(const char *text, char out[ME_ID_MAX]) {
    if (!id_text(text, ME_ID_MAX - 1)) {
        return ST_BAD_ARG;
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_name(const char *text, char out[ME_NAME_MAX]) {
    if (!id_text(text, ME_NAME_MAX - 1)) {
        return ST_BAD_ARG;
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_enum(const char *text, const char *const *allowed, int count,
                    char *out, size_t capacity) {
    int index;
    for (index = 0; index < count; ++index) {
        if (strcmp(text, allowed[index]) == 0) {
            if (strlen(text) >= capacity) {
                return ST_BAD_ARG;
            }
            strcpy(out, text);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_csv(const char *text, char ids[][ME_ID_MAX], int limit, int *count) {
    const char *start = text;
    int used = 0;
    while (1) {
        const char *comma = strchr(start, ',');
        size_t length = comma == NULL ? strlen(start) : (size_t)(comma - start);
        char piece[ME_ID_MAX];
        int index;
        if (length == 0 || length > ME_ID_MAX - 1 || used >= limit) {
            return ST_BAD_ARG;
        }
        memcpy(piece, start, length);
        piece[length] = '\0';
        if (lex_id(piece, ids[used]) != ST_OK) {
            return ST_BAD_ARG;
        }
        for (index = 0; index < used; ++index) {
            if (strcmp(ids[index], ids[used]) == 0) {
                return ST_BAD_ARG;
            }
        }
        used += 1;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    *count = used;
    return ST_OK;
}
