#include "common.h"

static bool ascii_identifier(const char *value) {
    size_t length = strlen(value);
    size_t index = 0;
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        unsigned char c = (unsigned char)value[index];
        bool digit = c >= '0' && c <= '9';
        bool upper = c >= 'A' && c <= 'Z';
        bool lower = c >= 'a' && c <= 'z';
        if (!(digit || upper || lower || c == '-' || c == '_')) {
            return false;
        }
    }
    return true;
}

StatusCode lex_is_blank(const char *line) {
    size_t index = 0;
    for (index = 0; line[index] != '\0'; ++index) {
        if (!isspace((unsigned char)line[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require_id(const char *raw, char *value, char *error) {
    if (!ascii_identifier(raw)) {
        strcpy(error, "ERR ARG");
        return ST_BAD_ARG;
    }
    strcpy(value, raw);
    return ST_OK;
}

StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high,
                          int64_t *value, char *error) {
    const char *cursor = raw;
    bool negative = false;
    int64_t magnitude = 0;
    if (*cursor == '-') {
        negative = true;
        ++cursor;
    }
    if (*cursor == '\0') {
        strcpy(error, "ERR ARG");
        return ST_BAD_ARG;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            strcpy(error, "ERR ARG");
            return ST_BAD_ARG;
        }
        if (magnitude > (INT64_MAX - 9) / 10) {
            strcpy(error, "ERR BOUNDS");
            return ST_BOUNDS;
        }
        magnitude = magnitude * 10 + (*cursor - '0');
        ++cursor;
    }
    if (negative) {
        magnitude = -magnitude;
    }
    if (magnitude < low || magnitude > high) {
        strcpy(error, "ERR BOUNDS");
        return ST_BOUNDS;
    }
    *value = magnitude;
    return ST_OK;
}

StatusCode lex_decode_list(const char *raw, char ids[][MAX_ID_LEN + 1],
                           int *count, char *error) {
    char work[160];
    char *start = work;
    char *cursor = work;
    char parsed[8][MAX_ID_LEN + 1];
    int total = 0;
    int index = 0;
    size_t length = strlen(raw);
    if (length >= sizeof(work) || length == 0) {
        strcpy(error, "ERR ARG");
        return ST_BAD_ARG;
    }
    memcpy(work, raw, length + 1);
    for (cursor = work; ; ++cursor) {
        bool last = false;
        if (*cursor != ',' && *cursor != '\0') {
            continue;
        }
        last = *cursor == '\0';
        if (!last) {
            *cursor = '\0';
        }
        if (!ascii_identifier(start)) {
            strcpy(error, "ERR ARG");
            return ST_BAD_ARG;
        }
        if (total >= 8) {
            strcpy(error, "ERR PARTY_SIZE");
            return ST_PARTY_SIZE;
        }
        strcpy(parsed[total], start);
        ++total;
        if (last) {
            break;
        }
        start = cursor + 1;
    }
    if (total < 3 || total > MAX_PARTY_MEMBERS) {
        strcpy(error, "ERR PARTY_SIZE");
        return ST_PARTY_SIZE;
    }
    for (index = 0; index < total; ++index) {
        int other = 0;
        for (other = index + 1; other < total; ++other) {
            if (strcmp(parsed[index], parsed[other]) == 0) {
                strcpy(error, "ERR MEMBER_DUP");
                return ST_MEMBER_DUP;
            }
        }
        strcpy(ids[index], parsed[index]);
    }
    *count = total;
    return ST_OK;
}

StatusCode lex_parse_line(const char *line, char *command, size_t command_size,
                          KeyValue *args, int *arg_count, char *error) {
    const char *cursor = line;
    char token[256];
    int count = 0;
    bool first = true;
    *arg_count = 0;
    while (*cursor != '\0') {
        size_t length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        while (cursor[length] != '\0' &&
               !isspace((unsigned char)cursor[length])) {
            ++length;
        }
        if (length >= sizeof(token)) {
            strcpy(error, "ERR SYNTAX");
            return ST_SYNTAX;
        }
        memcpy(token, cursor, length);
        token[length] = '\0';
        cursor += length;
        if (first) {
            size_t index = 0;
            if (length >= command_size) {
                strcpy(error, "ERR SYNTAX");
                return ST_SYNTAX;
            }
            for (index = 0; index <= length; ++index) {
                command[index] = (char)toupper((unsigned char)token[index]);
            }
            first = false;
            continue;
        }
        {
            char *equals = strchr(token, '=');
            char *second = equals == NULL ? NULL : strchr(equals + 1, '=');
            if (equals == NULL || second != NULL || count >= MAX_ARGS) {
                strcpy(error, "ERR SYNTAX");
                return ST_SYNTAX;
            }
            *equals = '\0';
            if (equals == token || equals[1] == '\0' ||
                strlen(token) >= sizeof(args[count].key) ||
                strlen(equals + 1) >= sizeof(args[count].value)) {
                strcpy(error, "ERR SYNTAX");
                return ST_SYNTAX;
            }
            {
                int prior = 0;
                for (prior = 0; prior < count; ++prior) {
                    if (strcmp(args[prior].key, token) == 0) {
                        strcpy(error, "ERR SYNTAX");
                        return ST_SYNTAX;
                    }
                }
            }
            strcpy(args[count].key, token);
            strcpy(args[count].value, equals + 1);
            ++count;
        }
    }
    *arg_count = count;
    return ST_OK;
}
