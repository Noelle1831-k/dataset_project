#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_RANGE: return "RANGE";
    case ST_UNKNOWN: return "UNKNOWN";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    default: return "OK";
    }
}

bool lex_identifier(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > DOM_ID_MAX) return false;
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) return false;
    }
    return true;
}

static bool lex_known(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
           strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0 ||
           strcmp(command, "INSPECT") == 0 || strcmp(command, "LEADERBOARD") == 0 ||
           strcmp(command, "REPORT") == 0;
}

static void lex_add_field(ParseResult *out, const char *key, const char *value) {
    Field *field = &out->fields[out->nfields];
    snprintf(field->key, sizeof(field->key), "%s", key);
    snprintf(field->value, sizeof(field->value), "%s", value);
    out->nfields += 1;
}

void lex_parse(const char *line, ParseResult *out) {
    char work[4096];
    memset(out, 0, sizeof(*out));
    snprintf(work, sizeof(work), "%s", line);
    char *save = NULL;
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        out->blank = true;
        return;
    }
    if (strcmp(token, "QUIT") == 0) {
        snprintf(out->command, sizeof(out->command), "EXIT");
    } else {
        snprintf(out->command, sizeof(out->command), "%s", token);
    }
    if (strcmp(out->command, "EXIT") == 0) {
        token = strtok(NULL, " \t\r\n");
        if (token == NULL) {
            out->stop = true;
        } else {
            out->status = ST_BAD_ARG;
        }
        return;
    }
    if (!lex_known(out->command)) {
        out->status = ST_UNKNOWN;
        return;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            out->status = ST_SYNTAX;
            return;
        }
        if (equals == token || equals[1] == '\0' || out->nfields >= LEX_MAX_FIELDS) {
            out->status = ST_SYNTAX;
            return;
        }
        *equals = '\0';
        if (strlen(token) >= LEX_KEY_MAX || strlen(equals + 1) >= LEX_VALUE_MAX ||
            lex_find(out, token) != NULL) {
            out->status = ST_SYNTAX;
            return;
        }
        lex_add_field(out, token, equals + 1);
    }
    (void)save;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    size_t length = strlen(text);
    if (length == 0 || (length > 1 && text[0] == '0')) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)text[index])) return ST_BAD_ARG;
    }
    if (length > 18) return ST_RANGE;
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno != 0 || end == NULL || *end != '\0') return ST_RANGE;
    if (parsed < low || parsed > high) return ST_RANGE;
    *value = (int64_t)parsed;
    return ST_OK;
}

const Field *lex_find(const ParseResult *parsed, const char *key) {
    for (size_t index = 0; index < parsed->nfields; ++index) {
        if (strcmp(parsed->fields[index].key, key) == 0) return &parsed->fields[index];
    }
    return NULL;
}

bool lex_allowed(const ParseResult *parsed, const char *const *allowed, size_t count) {
    for (size_t index = 0; index < parsed->nfields; ++index) {
        bool found = false;
        for (size_t item = 0; item < count; ++item) {
            if (strcmp(parsed->fields[index].key, allowed[item]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}
