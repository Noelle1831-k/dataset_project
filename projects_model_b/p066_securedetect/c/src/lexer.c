#include "common.h"

void lex_upper(char *text) {
    for (; *text != '\0'; text += 1) {
        if (*text >= 'a' && *text <= 'z') {
            *text = (char)(*text - 32);
        }
    }
}

void lex_lower(char *text) {
    for (; *text != '\0'; text += 1) {
        if (*text >= 'A' && *text <= 'Z') {
            *text = (char)(*text + 32);
        }
    }
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->count; index += 1) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

bool lex_has(const ParsedLine *line, const char *key) {
    return lex_arg(line, key) != NULL;
}

StatusCode lex_check_args(const ParsedLine *line, const char *allowed[], int nallowed,
                          const char *required[], int nrequired, const char **err) {
    for (int index = 0; index < line->count; index += 1) {
        bool known = false;
        for (int slot = 0; slot < nallowed; slot += 1) {
            if (strcmp(line->keys[index], allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            *err = "ARG_UNKNOWN";
            return ST_BAD_ARG;
        }
    }
    for (int slot = 0; slot < nrequired; slot += 1) {
        if (!lex_has(line, required[slot])) {
            *err = "ARG_MISSING";
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_tokenize(const char *line, ParsedLine *out, const char **err) {
    char buffer[2048];
    snprintf(buffer, sizeof(buffer), "%s", line);
    out->count = 0;
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        return ST_EMPTY;
    }
    if (strlen(token) >= KEY_SIZE) {
        *err = "SYNTAX";
        return ST_SYNTAX;
    }
    snprintf(out->command, KEY_SIZE, "%s", token);
    lex_upper(out->command);
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        if (out->count >= MAX_ARGS) {
            *err = "SYNTAX";
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            *err = "SYNTAX";
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        if (strlen(key) >= KEY_SIZE) {
            *err = "ARG_UNKNOWN";
            return ST_BAD_ARG;
        }
        if (strlen(value) >= VALUE_SIZE) {
            *err = "VALUE";
            return ST_VALUE;
        }
        lex_lower(key);
        for (int index = 0; index < out->count; index += 1) {
            if (strcmp(out->keys[index], key) == 0) {
                *err = "ARG_DUP";
                return ST_BAD_ARG;
            }
        }
        snprintf(out->keys[out->count], KEY_SIZE, "%s", key);
        snprintf(out->values[out->count], VALUE_SIZE, "%s", value);
        out->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

static bool valid_id_char(char value, bool first) {
    bool alpha = (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z') ||
                 (value >= '0' && value <= '9');
    if (first) {
        return alpha;
    }
    return alpha || value == '_' || value == '-';
}

StatusCode lex_id(const char *text, char out[ID_SIZE], const char **err) {
    size_t length = strlen(text);
    if (length == 0 || length >= ID_SIZE || !valid_id_char(text[0], true)) {
        *err = "VALUE";
        return ST_VALUE;
    }
    for (size_t index = 1; index < length; index += 1) {
        if (!valid_id_char(text[index], false)) {
            *err = "VALUE";
            return ST_VALUE;
        }
    }
    snprintf(out, ID_SIZE, "%s", text);
    lex_upper(out);
    return ST_OK;
}

StatusCode lex_word(const char *text, char out[WORD_SIZE], const char **err) {
    size_t length = strlen(text);
    if (length == 0 || length >= WORD_SIZE) {
        *err = "VALUE";
        return ST_VALUE;
    }
    for (size_t index = 0; index < length; index += 1) {
        char value = text[index];
        bool valid = (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z') ||
                     (value >= '0' && value <= '9') || value == '_' || value == '-' ||
                     value == '.';
        if (!valid) {
            *err = "VALUE";
            return ST_VALUE;
        }
    }
    snprintf(out, WORD_SIZE, "%s", text);
    return ST_OK;
}

StatusCode lex_status(const char *text, char out[STATUS_SIZE], const char **err) {
    if (strlen(text) >= STATUS_SIZE) {
        *err = "VALUE";
        return ST_VALUE;
    }
    snprintf(out, STATUS_SIZE, "%s", text);
    lex_upper(out);
    if (strcmp(out, "OPEN") != 0 && strcmp(out, "MITIGATED") != 0 &&
        strcmp(out, "IGNORED") != 0) {
        *err = "VALUE";
        return ST_VALUE;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out,
                   const char **err) {
    size_t index = 0;
    bool negative = false;
    if (text[index] == '-') {
        negative = true;
        index += 1;
    }
    if (text[index] == '\0') {
        *err = "SYNTAX";
        return ST_SYNTAX;
    }
    for (size_t scan = index; text[scan] != '\0'; scan += 1) {
        if (text[scan] < '0' || text[scan] > '9') {
            *err = "SYNTAX";
            return ST_SYNTAX;
        }
    }
    int64_t number = 0;
    for (; text[index] != '\0'; index += 1) {
        if (number <= 100000000) {
            number = number * 10 + (text[index] - '0');
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        *err = "RANGE";
        return ST_RANGE;
    }
    *out = number;
    return ST_OK;
}
