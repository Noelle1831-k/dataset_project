#include "common.h"

static bool ascii_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

const char *lex_status(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_RANGE: return "RANGE";
        case ST_LIMIT: return "LIMIT";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "";
    }
}

char *lex_lower(char *text) {
    for (char *p = text; *p != '\0'; ++p) {
        if (*p >= 'A' && *p <= 'Z') {
            *p = (char)(*p + ('a' - 'A'));
        }
    }
    return text;
}

bool lex_valid_key(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16 || !ascii_alpha(text[0])) {
        return false;
    }
    for (size_t i = 1; i < length; ++i) {
        char ch = text[i];
        if (!ascii_alpha(ch) && !ascii_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_tag(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    if (!ascii_alpha(text[0]) && !ascii_digit(text[0])) {
        return false;
    }
    for (size_t i = 1; i < length; ++i) {
        char ch = text[i];
        if (!ascii_alpha(ch) && !ascii_digit(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_int(const char *text, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return ST_SYNTAX;
    }
    const char *p = text;
    bool negative = false;
    if (*p == '+' || *p == '-') {
        negative = *p == '-';
        ++p;
    }
    if (*p == '\0') {
        return ST_SYNTAX;
    }
    uint64_t limit = negative ? ((uint64_t)INT64_MAX + 1U) : (uint64_t)INT64_MAX;
    uint64_t magnitude = 0;
    for (; *p != '\0'; ++p) {
        if (!ascii_digit(*p)) {
            return ST_SYNTAX;
        }
        uint64_t digit = (uint64_t)(*p - '0');
        if (magnitude > (limit - digit) / 10U) {
            return ST_SYNTAX;
        }
        magnitude = magnitude * 10U + digit;
    }
    if (negative && magnitude == ((uint64_t)INT64_MAX + 1U)) {
        *value = INT64_MIN;
    } else {
        *value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    }
    return ST_OK;
}

const Arg *lex_find_arg(const Args *args, const char *key) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return &args->items[i];
        }
    }
    return NULL;
}

StatusCode lex_read_int(const Args *args, const char *key, bool required, int64_t fallback,
                        int64_t *value) {
    const Arg *arg = lex_find_arg(args, key);
    if (arg == NULL) {
        *value = fallback;
        return required ? ST_BAD_ARG : ST_OK;
    }
    return lex_parse_int(arg->value, value);
}

StatusCode lex_parse_line(char *line, Parsed *parsed) {
    parsed->error = ST_OK;
    parsed->command[0] = '\0';
    parsed->args.count = 0;
    char *cursor = line;
    int token_index = 0;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t') {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        char *token = cursor;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t') {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        if (token_index == 0) {
            size_t length = strlen(token);
            if (length < 1 || length > 16) {
                parsed->error = ST_SYNTAX;
                return parsed->error;
            }
            for (size_t i = 0; i < length; ++i) {
                if (!ascii_alpha(token[i]) && token[i] != '_') {
                    parsed->error = ST_SYNTAX;
                    return parsed->error;
                }
                if (token[i] >= 'a' && token[i] <= 'z') {
                    token[i] = (char)(token[i] - ('a' - 'A'));
                }
            }
            memcpy(parsed->command, token, length + 1);
        } else {
            char *eq = strchr(token, '=');
            if (eq == NULL || strchr(eq + 1, '=') != NULL) {
                parsed->error = ST_SYNTAX;
                return parsed->error;
            }
            *eq = '\0';
            char *key = token;
            if (!lex_valid_key(key)) {
                parsed->error = ST_SYNTAX;
                return parsed->error;
            }
            lex_lower(key);
            if (lex_find_arg(&parsed->args, key) != NULL) {
                parsed->error = ST_BAD_ARG;
                return parsed->error;
            }
            if (parsed->args.count >= P387_MAX_ARGS) {
                parsed->error = ST_BAD_ARG;
                return parsed->error;
            }
            Arg *arg = &parsed->args.items[parsed->args.count++];
            memcpy(arg->key, key, strlen(key) + 1);
            arg->value = eq + 1;
        }
        ++token_index;
    }
    if (token_index == 0) {
        parsed->error = ST_SYNTAX;
    }
    return parsed->error;
}

StatusCode lex_split_ids(const char *text, char ids[][17], int capacity, int *count) {
    const char *segment = text == NULL ? "" : text;
    int found = 0;
    while (true) {
        const char *comma = strchr(segment, ',');
        size_t length = comma == NULL ? strlen(segment) : (size_t)(comma - segment);
        if (length > 0) {
            ++found;
            if (found <= capacity) {
                if (length > 16) {
                    return ST_BAD_ARG;
                }
                memcpy(ids[found - 1], segment, length);
                ids[found - 1][length] = '\0';
            }
        }
        if (comma == NULL) {
            break;
        }
        segment = comma + 1;
    }
    if (found > capacity) {
        return ST_BAD_ARG;
    }
    *count = found;
    return ST_OK;
}
