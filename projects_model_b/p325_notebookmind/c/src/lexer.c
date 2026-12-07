#include "common.h"

void out_init(Output *out) {
    memset(out, 0, sizeof(*out));
}

void out_push(Output *out, const char *format, ...) {
    if (out->count < 0 || out->count >= OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_LINE_LEN, format, args);
    va_end(args);
    out->count += 1;
}

void out_error(Output *out, const char *code, const char *detail) {
    if (detail == NULL || detail[0] == '\0') {
        out_push(out, "ERR %s", code);
    } else {
        out_push(out, "ERR %s %s", code, detail);
    }
}

static bool ascii_text(const char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if ((unsigned char)text[i] > 127) {
            return false;
        }
    }
    return true;
}

Line lex_line(const char *text) {
    Line line;
    memset(&line, 0, sizeof(line));
    char copy[4096];
    size_t length = strlen(text);
    if (length == 0 || length >= sizeof(copy)) {
        line.syntactic = true;
        return line;
    }
    memcpy(copy, text, length + 1);
    char *token = strtok(copy, " \t\r\n");
    if (token == NULL) {
        line.syntactic = true;
        return line;
    }
    if (strlen(token) >= VERB_BUF) {
        line.syntactic = true;
        return line;
    }
    memcpy(line.verb, token, strlen(token) + 1);
    for (size_t i = 0; line.verb[i] != '\0'; i += 1) {
        line.verb[i] = (char)toupper((unsigned char)line.verb[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (line.nfields >= MAX_FIELDS || strlen(token) >= VALUE_BUF) {
            line.syntactic = true;
            line.nfields = 0;
            return line;
        }
        char *cut = strchr(token, '=');
        if (cut == NULL || cut == token || cut[1] == '\0') {
            line.syntactic = true;
            line.nfields = 0;
            return line;
        }
        *cut = '\0';
        const char *key = token;
        const char *value = cut + 1;
        if (strlen(key) >= KEY_BUF || !ascii_text(key)) {
            line.syntactic = true;
            line.nfields = 0;
            return line;
        }
        Field *field = &line.fields[line.nfields];
        memcpy(field->key, key, strlen(key) + 1);
        memcpy(field->value, value, strlen(value) + 1);
        for (size_t i = 0; field->key[i] != '\0'; i += 1) {
            field->key[i] = (char)tolower((unsigned char)field->key[i]);
        }
        line.nfields += 1;
    }
    return line;
}

const char *lex_get(const FieldMap *map, const char *key) {
    for (int i = 0; i < map->count; i += 1) {
        if (strcmp(map->fields[i].key, key) == 0) {
            return map->fields[i].value;
        }
    }
    return NULL;
}

bool lex_has(const FieldMap *map, const char *key) {
    return lex_get(map, key) != NULL;
}

bool lex_gather(const Field *fields, int nfields, const char *const *allowed,
                int allowed_count, FieldMap *out) {
    memset(out, 0, sizeof(*out));
    for (int i = 0; i < nfields; i += 1) {
        bool known = false;
        for (int j = 0; j < allowed_count; j += 1) {
            if (strcmp(fields[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known || lex_has(out, fields[i].key)) {
            return false;
        }
        if (out->count >= MAX_FIELDS) {
            return false;
        }
        out->fields[out->count] = fields[i];
        out->count += 1;
    }
    return true;
}

StatusCode lex_parse_i64(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    bool negative = text[0] == '-';
    const char *body = negative ? text + 1 : text;
    size_t length = strlen(body);
    if (length == 0 || length > 9) {
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    for (size_t i = 0; i < length; i += 1) {
        if (body[i] < '0' || body[i] > '9') {
            return ST_BAD_ARG;
        }
        parsed = parsed * 10 + (body[i] - '0');
    }
    *value = negative ? -parsed : parsed;
    return ST_OK;
}

bool lex_valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_label(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > LABEL_MAX) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

