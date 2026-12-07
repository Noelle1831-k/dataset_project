#include "common.h"

static bool lex_digits(const char *text) {
    const size_t length = strlen(text);
    size_t index;
    if (length == 0 || length > 18) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
    }
    return true;
}

bool lex_read(const char *raw, Lexed *out) {
    char work[QUEST_LINE_MAX];
    char *token;
    size_t index;
    snprintf(work, sizeof(work), "%s", raw);
    out->field_count = 0;
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return false;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (index = 0; index < strlen(out->command); ++index) {
        out->command[index] = (char)toupper((unsigned char)out->command[index]);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL && out->field_count < QUEST_FIELD_MAX) {
        snprintf(out->fields[out->field_count], QUEST_TOKEN_MAX, "%s", token);
        out->field_count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return true;
}

bool lex_identifier(const char *text) {
    const size_t length = strlen(text);
    size_t index;
    if (length == 0 || length > QUEST_ID_MAX) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (index = 0; index < length; ++index) {
        if (!((text[index] >= 'a' && text[index] <= 'z') ||
              (text[index] >= '0' && text[index] <= '9'))) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t *out) {
    if (!lex_digits(text)) {
        return false;
    }
    *out = (int64_t)strtoll(text, NULL, 10);
    return true;
}

bool lex_bounded_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value;
    if (!lex_parse_int(text, &value) || value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_arity(const Lexed *line, size_t expected) {
    return line->field_count == expected;
}

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_BAD_ID: return "ID";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_OK: return "OK";
    }
    return "UNKNOWN";
}
