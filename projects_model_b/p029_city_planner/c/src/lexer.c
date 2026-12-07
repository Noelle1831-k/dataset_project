#include "common.h"

static const char *CODES[] = {
    "OK", "SYNTAX", "COMMAND", "RANGE", "STATE", "KIND", "EXISTS",
    "NOT_FOUND", "FUNDS", "LIMIT", "EMPTY", "MODE", "SORT"
};

const char *status_code_name(StatusCode code) {
    int index = (int)code;
    if (index < 0 || index > ST_SORT) {
        return "SYNTAX";
    }
    return CODES[index];
}

static bool is_space_char(char value) {
    return value == ' ' || value == '\t' || value == '\r' || value == '\n';
}

static bool allowed_field(const char *command, const char *key) {
    if (strcmp(command, "INIT") == 0) return strcmp(key, "budget") == 0;
    if (strcmp(command, "BUILD") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "kind") == 0 ||
               strcmp(key, "district") == 0;
    }
    if (strcmp(command, "UPGRADE") == 0 || strcmp(command, "DEMOLISH") == 0) {
        return strcmp(key, "id") == 0;
    }
    if (strcmp(command, "STEP") == 0 || strcmp(command, "ROLLBACK") == 0) {
        return strcmp(key, "n") == 0;
    }
    if (strcmp(command, "QUERY") == 0) {
        return strcmp(key, "mode") == 0 || strcmp(key, "kind") == 0 ||
               strcmp(key, "district") == 0 || strcmp(key, "sort") == 0 ||
               strcmp(key, "order") == 0 || strcmp(key, "limit") == 0;
    }
    return false;
}

static bool known_command(const char *command) {
    return strcmp(command, "INIT") == 0 || strcmp(command, "BUILD") == 0 ||
           strcmp(command, "UPGRADE") == 0 || strcmp(command, "DEMOLISH") == 0 ||
           strcmp(command, "STEP") == 0 || strcmp(command, "ROLLBACK") == 0 ||
           strcmp(command, "QUERY") == 0;
}

StatusCode lex_parse_line(const char *line, ParsedRequest *request) {
    memset(request, 0, sizeof(*request));
    const char *cursor = line;
    char token[40];
    while (is_space_char(*cursor)) cursor += 1;
    if (*cursor == '\0') return ST_OK;
    request->present = true;
    size_t length = 0;
    while (*cursor != '\0' && !is_space_char(*cursor)) {
        if (length + 1 >= sizeof(token)) return ST_SYNTAX;
        token[length++] = *cursor++;
    }
    token[length] = '\0';
    length = length > 8 ? 8 : length;
    for (size_t index = 0; index < length; ++index) {
        request->command[index] = (char)toupper((unsigned char)token[index]);
    }
    request->command[length] = '\0';
    if (strcmp(request->command, "EXIT") == 0 ||
        strcmp(request->command, "QUIT") == 0) {
        while (is_space_char(*cursor)) cursor += 1;
        if (*cursor != '\0') return ST_SYNTAX;
        request->stop = true;
        return ST_OK;
    }
    if (!known_command(request->command)) return ST_COMMAND;
    while (true) {
        while (is_space_char(*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        char part[40];
        length = 0;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            if (length + 1 >= sizeof(part)) return ST_SYNTAX;
            part[length++] = *cursor++;
        }
        part[length] = '\0';
        char *equals = strchr(part, '=');
        if (equals == NULL || equals == part || equals[1] == '\0') return ST_SYNTAX;
        *equals = '\0';
        const char *key = part;
        const char *value = equals + 1;
        if (strlen(key) >= sizeof(request->fields[0].key) ||
            strlen(value) >= sizeof(request->fields[0].value)) return ST_SYNTAX;
        if (!allowed_field(request->command, key)) return ST_SYNTAX;
        if (request->field_count >= CITY_MAX_FIELDS) return ST_SYNTAX;
        for (int index = 0; index < request->field_count; ++index) {
            if (strcmp(request->fields[index].key, key) == 0) return ST_SYNTAX;
        }
        Field *field = &request->fields[request->field_count++];
        snprintf(field->key, sizeof(field->key), "%s", key);
        snprintf(field->value, sizeof(field->value), "%s", value);
    }
    return ST_OK;
}

bool lex_has_field(const ParsedRequest *request, const char *key) {
    for (int index = 0; index < request->field_count; ++index) {
        if (strcmp(request->fields[index].key, key) == 0) return true;
    }
    return false;
}

const char *lex_field(const ParsedRequest *request, const char *key) {
    for (int index = 0; index < request->field_count; ++index) {
        if (strcmp(request->fields[index].key, key) == 0) {
            return request->fields[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_int(const ParsedRequest *request, const char *key,
                         int64_t fallback, int64_t low, int64_t high,
                         int64_t *value) {
    const char *text = lex_field(request, key);
    if (text == NULL) {
        *value = fallback;
        return ST_OK;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 12) return ST_SYNTAX;
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == length) return ST_SYNTAX;
    for (size_t index = start; index < length; ++index) {
        if (!isdigit((unsigned char)text[index])) return ST_SYNTAX;
    }
    int64_t parsed = 0;
    for (size_t index = start; index < length; ++index) {
        parsed = parsed * 10 + (int64_t)(text[index] - '0');
    }
    if (start == 1) parsed = -parsed;
    if (parsed < low || parsed > high) return ST_RANGE;
    *value = parsed;
    return ST_OK;
}

static bool ident_char(char value) {
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z') ||
           (value >= '0' && value <= '9') || value == '_' || value == '-';
}

StatusCode lex_parse_ident(const ParsedRequest *request, const char *key,
                           bool required, char *output, size_t capacity) {
    const char *text = lex_field(request, key);
    if (text == NULL) {
        if (required) return ST_SYNTAX;
        output[0] = '\0';
        return ST_OK;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 16 || length + 1 > capacity) return ST_SYNTAX;
    for (size_t index = 0; index < length; ++index) {
        if (!ident_char(text[index])) return ST_SYNTAX;
    }
    memcpy(output, text, length + 1);
    return ST_OK;
}

StatusCode lex_parse_choice(const ParsedRequest *request, const char *key,
                            const char *const *valid, int valid_count,
                            const char *fallback, StatusCode error_code,
                            char *output, size_t capacity) {
    const char *text = lex_field(request, key);
    if (text == NULL) text = fallback;
    if (strlen(text) + 1 > capacity) return ST_SYNTAX;
    size_t length = strlen(text);
    for (size_t index = 0; index < length; ++index) {
        output[index] = (char)tolower((unsigned char)text[index]);
    }
    output[length] = '\0';
    for (int index = 0; index < valid_count; ++index) {
        if (strcmp(output, valid[index]) == 0) return ST_OK;
    }
    return error_code;
}
