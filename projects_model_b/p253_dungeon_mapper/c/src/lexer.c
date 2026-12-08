#include "common.h"

static void lex_fail(LexError *error, const char *code, const char *field) {
    snprintf(error->code, sizeof(error->code), "%s", code);
    snprintf(error->field, sizeof(error->field), "%s", field == NULL ? "" : field);
}

void lex_lines_init(LineList *lines) {
    lines->count = 0;
    lines->items[0][0] = '\0';
}

void lex_lines_add(LineList *lines, const char *format, ...) {
    va_list args;
    if (lines->count >= LEX_MAX_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(lines->items[lines->count], LEX_LINE_CAP, format, args);
    va_end(args);
    lines->count += 1;
}

typedef struct {
    const char *required[6];
    int required_count;
    const char *optional[6];
    int optional_count;
} CommandSpec;

static bool lex_spec(const char *command, CommandSpec *spec) {
    spec->required_count = 0;
    spec->optional_count = 0;
    if (strcmp(command, "INIT") == 0) {
        spec->required[0] = "width";
        spec->required[1] = "height";
        spec->required[2] = "budget";
        spec->required_count = 3;
    } else if (strcmp(command, "PLACE") == 0) {
        spec->required[0] = "id";
        spec->required[1] = "kind";
        spec->required[2] = "x";
        spec->required[3] = "y";
        spec->required[4] = "value";
        spec->required[5] = "risk";
        spec->required_count = 6;
    } else if (strcmp(command, "LINK") == 0) {
        spec->required[0] = "from";
        spec->required[1] = "to";
        spec->required_count = 2;
    } else if (strcmp(command, "REMOVE") == 0) {
        spec->required[0] = "id";
        spec->required_count = 1;
    } else if (strcmp(command, "QUERY") == 0) {
        spec->optional[0] = "kind";
        spec->optional[1] = "min_value";
        spec->optional[2] = "max_risk";
        spec->optional[3] = "sort";
        spec->optional[4] = "top";
        spec->optional_count = 5;
    } else if (strcmp(command, "REPORT") == 0) {
        spec->required_count = 0;
    } else if (strcmp(command, "ROLLBACK") == 0) {
        spec->optional[0] = "steps";
        spec->optional_count = 1;
    } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        spec->required_count = 0;
    } else {
        return false;
    }
    return true;
}

bool lex_is_id(const char *text) {
    size_t length;
    size_t index;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length < 1 || length > 12 || !isalpha((unsigned char)text[0])) {
        return false;
    }
    for (index = 1; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

const char *lex_field(const Fields *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

const char *lex_require_id(const Fields *fields, const char *key,
                           LexError *error) {
    const char *value = lex_field(fields, key);
    if (value == NULL || !lex_is_id(value)) {
        lex_fail(error, "ARG", key);
        return NULL;
    }
    return value;
}

bool lex_decode_uint(const char *text, const char *field, int low, int high,
                     int *out, LexError *error) {
    long long value = 0;
    const char *cursor;
    if (text == NULL || text[0] == '\0') {
        lex_fail(error, "ARG", field);
        return false;
    }
    for (cursor = text; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            lex_fail(error, "ARG", field);
            return false;
        }
        if (value <= 1000000000LL) {
            value = value * 10 + (*cursor - '0');
        }
    }
    if (value < low || value > high || value > 1000000000LL) {
        lex_fail(error, "ARG", field);
        return false;
    }
    *out = (int)value;
    return true;
}

bool lex_parse_line(const char *line, Tokenized *out, LexError *error) {
    char text[512];
    char *token;
    CommandSpec spec;
    int index;
    int key_index;
    out->blank = true;
    out->command[0] = '\0';
    out->fields.count = 0;
    snprintf(text, sizeof(text), "%s", line == NULL ? "" : line);
    token = text;
    while (*token != '\0' && isspace((unsigned char)*token)) {
        ++token;
    }
    if (*token == '\0' || *token == '#') {
        return true;
    }
    out->blank = false;
    token = strtok(text, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(out->command)) {
        lex_fail(error, "SYNTAX", "");
        return false;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (index = 0; out->command[index] != '\0'; ++index) {
        out->command[index] = (char)toupper((unsigned char)out->command[index]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            lex_fail(error, "SYNTAX", "");
            return false;
        }
        if (out->fields.count >= LEX_MAX_FIELDS ||
            (size_t)(equals - token) >= LEX_KEY_CAP ||
            strlen(equals + 1) >= LEX_VALUE_CAP) {
            lex_fail(error, "SYNTAX", "");
            return false;
        }
        *equals = '\0';
        for (key_index = 0; key_index < out->fields.count; ++key_index) {
            if (strcmp(out->fields.items[key_index].key, token) == 0) {
                lex_fail(error, "SYNTAX", "");
                return false;
            }
        }
        snprintf(out->fields.items[out->fields.count].key, LEX_KEY_CAP,
                 "%s", token);
        snprintf(out->fields.items[out->fields.count].value, LEX_VALUE_CAP,
                 "%s", equals + 1);
        out->fields.count += 1;
    }
    if (!lex_spec(out->command, &spec)) {
        lex_fail(error, "UNKNOWN", out->command);
        return false;
    }
    for (index = 0; index < out->fields.count; ++index) {
        bool allowed = false;
        int item;
        for (item = 0; item < spec.required_count; ++item) {
            if (strcmp(out->fields.items[index].key, spec.required[item]) == 0) {
                allowed = true;
            }
        }
        for (item = 0; item < spec.optional_count; ++item) {
            if (strcmp(out->fields.items[index].key, spec.optional[item]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            lex_fail(error, "ARG", out->fields.items[index].key);
            return false;
        }
    }
    for (index = 0; index < spec.required_count; ++index) {
        if (lex_field(&out->fields, spec.required[index]) == NULL) {
            lex_fail(error, "ARG", spec.required[index]);
            return false;
        }
    }
    for (index = 0; index < out->fields.count; ++index) {
        const char *key = out->fields.items[index].key;
        if ((strcmp(key, "id") == 0 || strcmp(key, "from") == 0 ||
             strcmp(key, "to") == 0) &&
            !lex_is_id(out->fields.items[index].value)) {
            lex_fail(error, "ARG", key);
            return false;
        }
    }
    return true;
}
