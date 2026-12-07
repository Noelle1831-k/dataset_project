#include "app.h"

const char *const TEMPLATE_NAMES[TEMPLATE_COUNT] = {"plain", "grid", "dots"};
const char *const COLOR_NAMES[COLOR_COUNT] = {"red", "blue", "green",
                                              "amber", "violet"};
const char *const FONT_NAMES[FONT_COUNT] = {"sans", "serif", "mono"};
const char *const FIELD_NAMES[5] = {"title", "template", "color", "font",
                                    "priority"};

int parse_line(char *line, char **tokens, int max_tokens) {
    char *tok = strtok(line, " \t\r\n\v\f");
    int count = 0;
    while (tok != NULL) {
        if (count < max_tokens) {
            tokens[count] = tok;
        }
        count += 1;
        tok = strtok(NULL, " \t\r\n\v\f");
    }
    if (count > max_tokens) {
        return max_tokens + 1;
    }
    return count;
}

int parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *digits = text;
    if (text[0] == '-') {
        digits = text + 1;
    }
    if (digits[0] == '\0') {
        return 0;
    }
    for (const char *cursor = digits; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
    }
    long value = strtol(text, NULL, 10);
    if (value < (long)low || value > (long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
              ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int valid_title(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_TITLE) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '.' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

int enum_index(const char *text, const char *const *values, int size) {
    if (text == NULL) {
        return -1;
    }
    for (int index = 0; index < size; index++) {
        if (strcmp(text, values[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int parse_depth(const char *text, int *out) {
    return parse_int(text, 0, 64, out);
}

int parse_mode(const char *text, int *out) {
    return parse_int(text, 0, 1, out);
}

int validate_field(const char *field, const char *value, int *parsed,
                   const char **error) {
    *parsed = 0;
    *error = NULL;
    if (strcmp(field, "title") == 0) {
        if (!valid_title(value)) {
            *error = "TITLE";
            return 0;
        }
        return 1;
    }
    if (strcmp(field, "template") == 0) {
        int index = enum_index(value, TEMPLATE_NAMES, TEMPLATE_COUNT);
        if (index < 0) {
            *error = "TEMPLATE";
            return 0;
        }
        *parsed = index;
        return 1;
    }
    if (strcmp(field, "color") == 0) {
        int index = enum_index(value, COLOR_NAMES, COLOR_COUNT);
        if (index < 0) {
            *error = "COLOR";
            return 0;
        }
        *parsed = index;
        return 1;
    }
    if (strcmp(field, "font") == 0) {
        int index = enum_index(value, FONT_NAMES, FONT_COUNT);
        if (index < 0) {
            *error = "FONT";
            return 0;
        }
        *parsed = index;
        return 1;
    }
    if (strcmp(field, "priority") == 0) {
        int number = 0;
        if (!parse_int(value, 1, 100, &number)) {
            *error = "PRIORITY";
            return 0;
        }
        *parsed = number;
        return 1;
    }
    *error = "FIELD";
    return 0;
}
