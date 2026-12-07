#include "common.h"

static bool lex_all_digits(const char *text) {
    const char *cursor = text;
    if (*cursor == '+' || *cursor == '-') {
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
        cursor++;
    }
    return true;
}

static void lex_lower(char *text) {
    while (*text != '\0') {
        *text = (char)tolower((unsigned char)*text);
        text++;
    }
}

int lex_split(char *line, char **tokens, int maximum) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= maximum) {
            return -1;
        }
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

StatusCode lex_integer(const char *text, int64_t low, int64_t high, int64_t *out) {
    char *end = NULL;
    long long value;
    if (!lex_all_digits(text)) {
        return ST_SYNTAX;
    }
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_RANGE;
    }
    if ((int64_t)value < low || (int64_t)value > high) {
        return ST_RANGE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

static StatusCode lex_key(const char *text, char *out) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length == 0 || length >= ID_CAP) {
        return ST_SYNTAX;
    }
    for (index = 0; index < length; index++) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_' && text[index] != '-') {
            return ST_SYNTAX;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_id(const char *text, char *out) {
    return lex_key(text, out);
}

StatusCode lex_title(const char *text, char *out) {
    return lex_key(text, out);
}

StatusCode lex_status(const char *text, TaskStatus *out) {
    char copy[16];
    size_t length = strlen(text);
    if (length == 0 || length >= sizeof(copy)) {
        return ST_RANGE;
    }
    for (size_t index = 0; index < length; index++) {
        copy[index] = (char)toupper((unsigned char)text[index]);
    }
    copy[length] = '\0';
    if (strcmp(copy, "PENDING") == 0) {
        *out = STATUS_PENDING;
    } else if (strcmp(copy, "ACTIVE") == 0) {
        *out = STATUS_ACTIVE;
    } else if (strcmp(copy, "DONE") == 0) {
        *out = STATUS_DONE;
    } else {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode lex_filter(char **tokens, int count, FilterSpec *spec) {
    bool seen_status = false;
    bool seen_scheduled = false;
    bool seen_priority = false;
    bool seen_sort = false;
    bool seen_order = false;
    bool seen_limit = false;
    if (count == 0) {
        return ST_SYNTAX;
    }
    spec->has_status = false;
    spec->scheduled_mode = -1;
    spec->pmin = 0;
    spec->pmax = 100;
    spec->sort_key = SORT_ID;
    spec->descending = false;
    spec->limit = 100;
    for (int index = 0; index < count; index++) {
        char *token = tokens[index];
        char *equal = strchr(token, '=');
        char *key = token;
        char *value = NULL;
        char relation = '\0';
        bool fuzzy = false;
        size_t key_length = 0;
        if (equal == NULL || strchr(equal + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        key_length = (size_t)(equal - token);
        if (key_length == 0) {
            return ST_SYNTAX;
        }
        value = equal + 1;
        if (*value == '\0') {
            return ST_SYNTAX;
        }
        if (token[key_length - 1] == '>' || token[key_length - 1] == '<') {
            fuzzy = true;
            relation = token[key_length - 1];
            key_length--;
        }
        token[key_length] = '\0';
        lex_lower(key);
        if (strcmp(key, "status") == 0) {
            if (fuzzy || seen_status) {
                return ST_SYNTAX;
            }
            seen_status = true;
            if (lex_status(value, &spec->status) != ST_OK) {
                return ST_RANGE;
            }
            spec->has_status = true;
        } else if (strcmp(key, "scheduled") == 0) {
            if (fuzzy || seen_scheduled) {
                return ST_SYNTAX;
            }
            seen_scheduled = true;
            lex_lower(value);
            if (strcmp(value, "yes") == 0) {
                spec->scheduled_mode = 1;
            } else if (strcmp(value, "no") == 0) {
                spec->scheduled_mode = 0;
            } else {
                return ST_SYNTAX;
            }
        } else if (strcmp(key, "priority") == 0) {
            int64_t number = 0;
            StatusCode parsed = ST_OK;
            if (seen_priority) {
                return ST_SYNTAX;
            }
            seen_priority = true;
            parsed = lex_integer(value, PRIORITY_MIN, PRIORITY_MAX, &number);
            if (parsed != ST_OK) {
                return parsed;
            }
            if (!fuzzy) {
                spec->pmin = number;
                spec->pmax = number;
            } else if (relation == '>') {
                spec->pmin = number;
            } else {
                spec->pmax = number;
            }
        } else if (strcmp(key, "sort") == 0) {
            if (fuzzy || seen_sort) {
                return ST_SYNTAX;
            }
            seen_sort = true;
            lex_lower(value);
            if (strcmp(value, "id") == 0) {
                spec->sort_key = SORT_ID;
            } else if (strcmp(value, "title") == 0) {
                spec->sort_key = SORT_TITLE;
            } else if (strcmp(value, "priority") == 0) {
                spec->sort_key = SORT_PRIORITY;
            } else if (strcmp(value, "duration") == 0) {
                spec->sort_key = SORT_DURATION;
            } else if (strcmp(value, "start") == 0) {
                spec->sort_key = SORT_START;
            } else {
                return ST_SYNTAX;
            }
        } else if (strcmp(key, "order") == 0) {
            if (fuzzy || seen_order) {
                return ST_SYNTAX;
            }
            seen_order = true;
            lex_lower(value);
            if (strcmp(value, "asc") == 0) {
                spec->descending = false;
            } else if (strcmp(value, "desc") == 0) {
                spec->descending = true;
            } else {
                return ST_SYNTAX;
            }
        } else if (strcmp(key, "limit") == 0) {
            if (fuzzy || seen_limit) {
                return ST_SYNTAX;
            }
            seen_limit = true;
            StatusCode parsed = lex_integer(value, 1, 100, &spec->limit);
            if (parsed != ST_OK) {
                return parsed;
            }
        } else {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
