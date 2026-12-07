#include "common.h"

const char *st_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_CONFLICT: return "CONFLICT";
        case ST_RANGE: return "RANGE";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_OK: break;
    }
    return "";
}

StatusCode lex_parse(const char *line, char *command, size_t capacity, FieldMap *fields) {
    char buffer[1024];
    size_t length = strlen(line);
    if (length >= sizeof(buffer) || capacity == 0) {
        return ST_BAD_ARG;
    }
    memcpy(buffer, line, length + 1);
    fields->count = 0;
    command[0] = '\0';
    char *cursor = buffer;
    int token_index = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        char *token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
        if (token_index == 0) {
            size_t index = 0;
            while (token[index] != '\0' && index + 1 < capacity) {
                command[index] = (char)toupper((unsigned char)token[index]);
                index++;
            }
            command[index] = '\0';
        } else {
            char *equal = strchr(token, '=');
            if (equal == NULL || equal == token || equal[1] == '\0') {
                return ST_BAD_ARG;
            }
            size_t key_length = (size_t)(equal - token);
            size_t value_length = strlen(equal + 1);
            if (key_length >= 16 || value_length >= 64 || fields->count >= MAX_FIELDS) {
                return ST_BAD_ARG;
            }
            for (int prior = 0; prior < fields->count; prior++) {
                if (strncmp(fields->keys[prior], token, key_length) == 0 &&
                    fields->keys[prior][key_length] == '\0') {
                    return ST_BAD_ARG;
                }
            }
            memcpy(fields->keys[fields->count], token, key_length);
            fields->keys[fields->count][key_length] = '\0';
            memcpy(fields->values[fields->count], equal + 1, value_length + 1);
            fields->count++;
        }
        token_index++;
    }
    return ST_OK;
}

const char *lex_get(const FieldMap *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return fields->values[index];
        }
    }
    return NULL;
}

bool lex_check_keys(const FieldMap *fields, const char *const *allowed, int allowed_count) {
    for (int index = 0; index < fields->count; index++) {
        bool known = false;
        for (int check = 0; check < allowed_count; check++) {
            if (strcmp(fields->keys[index], allowed[check]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool lex_slug(const char *text, size_t width, char *output, size_t capacity) {
    size_t length = strlen(text);
    if (length == 0 || length > width || length + 1 > capacity) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char letter = text[index];
        bool digit = letter >= '0' && letter <= '9';
        bool upper = letter >= 'A' && letter <= 'Z';
        bool lower = letter >= 'a' && letter <= 'z';
        if (!(digit || upper || lower || letter == '_' || letter == '-')) {
            return false;
        }
    }
    memcpy(output, text, length + 1);
    return true;
}

bool lex_int(const char *text, int64_t minimum, int64_t maximum, int64_t *output) {
    const char *cursor = text;
    bool negative = false;
    uint64_t value = 0;
    if (*cursor == '+') {
        return false;
    }
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
        uint64_t digit = (uint64_t)(*cursor - '0');
        if (value > (uint64_t)INT64_MAX / 10) {
            return false;
        }
        value = value * 10 + digit;
        cursor++;
    }
    if (value > (uint64_t)INT64_MAX) {
        return false;
    }
    int64_t signed_value = negative ? -(int64_t)value : (int64_t)value;
    if (signed_value < minimum || signed_value > maximum) {
        return false;
    }
    *output = signed_value;
    return true;
}

bool lex_tags(const char *text, char tags[MAX_TAGS][13], int *tag_count) {
    *tag_count = 0;
    if (strcmp(text, "-") == 0) {
        return true;
    }
    size_t length = strlen(text);
    size_t start = 0;
    while (start <= length) {
        size_t comma = start;
        while (comma < length && text[comma] != ',') {
            comma++;
        }
        size_t part_length = comma - start;
        if (part_length == 0 || part_length > 12 || *tag_count >= MAX_TAGS) {
            return false;
        }
        char tag[13];
        memcpy(tag, text + start, part_length);
        tag[part_length] = '\0';
        char checked[13];
        if (!lex_slug(tag, 12, checked, sizeof(checked)) || strcmp(checked, "-") == 0) {
            return false;
        }
        for (int prior = 0; prior < *tag_count; prior++) {
            if (strcmp(tags[prior], checked) == 0) {
                return false;
            }
        }
        memcpy(tags[*tag_count], checked, part_length + 1);
        (*tag_count)++;
        if (comma == length) {
            break;
        }
        start = comma + 1;
    }
    return true;
}
