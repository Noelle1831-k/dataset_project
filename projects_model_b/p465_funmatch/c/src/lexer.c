#include "common.h"

void text_trim(const char *source, char *dest, size_t cap) {
    const char *first = source;
    while (*first != '\0' && isspace((unsigned char)*first)) {
        first += 1;
    }
    const char *last = first + strlen(first);
    while (last > first && isspace((unsigned char)last[-1])) {
        last -= 1;
    }
    size_t length = (size_t)(last - first);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dest, first, length);
    dest[length] = '\0';
}

void text_lower(const char *source, char *dest, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        dest[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    dest[index] = '\0';
}

void text_upper(const char *source, char *dest, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        dest[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    dest[index] = '\0';
}

StatusCode lex_tokenize(const char *line, ParsedLine *out) {
    char clean[MAX_LINE];
    char work[MAX_LINE];
    out->command[0] = '\0';
    out->field_count = 0;
    text_trim(line, clean, sizeof(clean));
    if (clean[0] == '\0') {
        return ST_OK;
    }
    memcpy(work, clean, strlen(clean) + 1);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    text_upper(token, out->command, sizeof(out->command));
    int count = 0;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *value = equals + 1;
        if (strlen(token) >= sizeof(out->fields[0].key) ||
            strlen(value) >= sizeof(out->fields[0].value)) {
            return ST_SYNTAX;
        }
        text_lower(token, out->fields[count].key,
                   sizeof(out->fields[count].key));
        memcpy(out->fields[count].value, value, strlen(value) + 1);
        for (int prior = 0; prior < count; prior += 1) {
            if (strcmp(out->fields[prior].key,
                       out->fields[count].key) == 0) {
                return ST_SYNTAX;
            }
        }
        count += 1;
    }
    out->field_count = count;
    return ST_OK;
}

Field *lex_field(ParsedLine *line, const char *key) {
    for (int index = 0; index < line->field_count; index += 1) {
        if (strcmp(line->fields[index].key, key) == 0) {
            return &line->fields[index];
        }
    }
    return NULL;
}

StatusCode lex_parse_uint(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    const int64_t limit = 2000000000LL;
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
        const int64_t digit = text[index] - '0';
        if (parsed > (limit - digit) / 10) {
            return ST_BAD_ARG;
        }
        parsed = parsed * 10 + digit;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_allow_only(const ParsedLine *line, const char *const *names,
                          int count) {
    for (int index = 0; index < line->field_count; index += 1) {
        bool found = false;
        for (int allowed = 0; allowed < count; allowed += 1) {
            if (strcmp(line->fields[index].key, names[allowed]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_BAD_NAME: return "NAME";
        case ST_BAD_THEME: return "THEME";
        case ST_BAD_DIFFICULTY: return "DIFFICULTY";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_MOVES: return "MOVES";
        case ST_MATCHES: return "MATCHES";
        case ST_TIME: return "TIME";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_TOP: return "TOP";
        case ST_SYNTAX: return "SYNTAX";
        case ST_OK: break;
    }
    return "ARG";
}

void result_ok(Result *result, const char *text) {
    result->ok = true;
    result->status = ST_OK;
    snprintf(result->text, sizeof(result->text), "%s", text);
}

void result_error(Result *result, StatusCode status) {
    result->ok = false;
    result->status = status;
    result->text[0] = '\0';
}
