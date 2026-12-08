#include "common.h"

const char *status_code(StatusCode code) {
    switch (code) {
        case ST_BAD_CMD: return "BAD_CMD";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_BAD_ID: return "BAD_ID";
        case ST_BAD_KEY: return "BAD_KEY";
        case ST_BAD_RANGE: return "BAD_RANGE";
        case ST_BAD_TYPE: return "BAD_TYPE";
        case ST_BAD_COLOR: return "BAD_COLOR";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_LIMIT: return "LIMIT";
        case ST_EMPTY: return "EMPTY";
        case ST_OK: break;
    }
    return "OK";
}

void lex_lower_copy(char *dst, size_t size, const char *src) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < size) {
        dst[index] = (char)tolower((unsigned char)src[index]);
        index += 1;
    }
    dst[index] = '\0';
}

int lex_split(char *line, char *keyword, size_t keyword_size, char *tokens[], int max_tokens) {
    char *parts[GM_MAX_TOKENS];
    int part_count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (part_count >= GM_MAX_TOKENS) {
            break;
        }
        parts[part_count] = cursor;
        part_count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
    }
    if (part_count == 0) {
        keyword[0] = '\0';
        return 0;
    }
    size_t index = 0;
    while (parts[0][index] != '\0' && index + 1 < keyword_size) {
        keyword[index] = (char)toupper((unsigned char)parts[0][index]);
        index += 1;
    }
    keyword[index] = '\0';
    int token_count = part_count - 1;
    if (token_count > max_tokens) {
        token_count = max_tokens;
    }
    for (int i = 0; i < token_count; i++) {
        tokens[i] = parts[i + 1];
    }
    return token_count;
}

static bool lex_allowed(const char *key, const char *const *allowed, int allowed_count) {
    for (int i = 0; i < allowed_count; i++) {
        if (strcmp(key, allowed[i]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_fields(char *tokens[], int count, const char *const *allowed, int allowed_count, FieldMap *out) {
    out->count = 0;
    for (int i = 0; i < count; i++) {
        char *token = tokens[i];
        char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_BAD_ARG;
        }
        *equals = '\0';
        if (strlen(token) >= sizeof(out->fields[0].key)) {
            return ST_BAD_KEY;
        }
        char key[24];
        lex_lower_copy(key, sizeof(key), token);
        if (key[0] == '\0' || !lex_allowed(key, allowed, allowed_count)) {
            return ST_BAD_KEY;
        }
        for (int j = 0; j < out->count; j++) {
            if (strcmp(out->fields[j].key, key) == 0) {
                return ST_BAD_ARG;
            }
        }
        if (out->count >= GM_MAX_FIELDS || strlen(equals + 1) >= sizeof(out->fields[0].value)) {
            return ST_BAD_ARG;
        }
        snprintf(out->fields[out->count].key, sizeof(out->fields[0].key), "%s", key);
        snprintf(out->fields[out->count].value, sizeof(out->fields[0].value), "%s", equals + 1);
        out->count += 1;
    }
    return ST_OK;
}

bool lex_has(const FieldMap *map, const char *key) {
    return lex_get(map, key) != NULL;
}

const char *lex_get(const FieldMap *map, const char *key) {
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->fields[i].key, key) == 0) {
            return map->fields[i].value;
        }
    }
    return NULL;
}

StatusCode lex_require(const FieldMap *map, const char *const *names, int count) {
    for (int i = 0; i < count; i++) {
        if (!lex_has(map, names[i])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const FieldMap *map, const char *key, i64 low, i64 high, i64 *out) {
    const char *raw = lex_get(map, key);
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    i64 value = 0;
    for (const char *cursor = raw; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (*cursor - '0');
        if (value > high) {
            return ST_BAD_RANGE;
        }
    }
    if (value < low) {
        return ST_BAD_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const FieldMap *map, char *out, size_t size) {
    const char *raw = lex_get(map, "id");
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(raw);
    bool valid = length > 0 && length <= GM_MAX_ID;
    if (valid) {
        char first = raw[0];
        valid = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
        for (size_t i = 1; valid && i < length; i++) {
            char ch = raw[i];
            bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
            bool digit = ch >= '0' && ch <= '9';
            valid = letter || digit || ch == '_';
        }
    }
    if (!valid || length + 1 > size) {
        return ST_BAD_ID;
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_color(const FieldMap *map, i64 rgb[3]) {
    const char *raw = lex_get(map, "color");
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    if (strlen(raw) != 6) {
        return ST_BAD_COLOR;
    }
    for (size_t i = 0; i < 6; i++) {
        char ch = raw[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'F';
        bool lower = ch >= 'a' && ch <= 'f';
        if (!digit && !upper && !lower) {
            return ST_BAD_COLOR;
        }
    }
    for (size_t channel = 0; channel < 3; channel++) {
        i64 value = 0;
        for (size_t offset = 0; offset < 2; offset++) {
            char ch = raw[channel * 2 + offset];
            i64 digit = ch - '0';
            if (ch >= 'A' && ch <= 'F') {
                digit = ch - 'A' + 10;
            } else if (ch >= 'a' && ch <= 'f') {
                digit = ch - 'a' + 10;
            }
            value = value * 16 + digit;
        }
        rgb[channel] = value;
    }
    return ST_OK;
}

StatusCode lex_type(const FieldMap *map, char *out, size_t size) {
    const char *raw = lex_get(map, "type");
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    char lower[8];
    lex_lower_copy(lower, sizeof(lower), raw);
    if (strcmp(lower, "linear") != 0 && strcmp(lower, "radial") != 0) {
        return ST_BAD_TYPE;
    }
    if (strlen(lower) + 1 > size) {
        return ST_BAD_ARG;
    }
    memcpy(out, lower, strlen(lower) + 1);
    return ST_OK;
}
