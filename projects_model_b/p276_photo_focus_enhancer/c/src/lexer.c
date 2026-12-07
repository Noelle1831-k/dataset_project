#include "common.h"

int lex_next_word(const char **cursor, char *word, size_t capacity) {
    const char *position = *cursor;
    while (*position != '\0' && isspace((unsigned char)*position)) {
        position++;
    }
    if (*position == '\0') {
        *cursor = position;
        return 0;
    }
    size_t length = 0;
    while (*position != '\0' && !isspace((unsigned char)*position)) {
        if (length + 1 >= capacity) {
            while (*position != '\0' && !isspace((unsigned char)*position)) {
                position++;
            }
            *cursor = position;
            word[capacity - 1] = '\0';
            return -1;
        }
        word[length] = *position;
        length++;
        position++;
    }
    word[length] = '\0';
    *cursor = position;
    return 1;
}

StatusCode lex_parse_int(const char *text, int64_t *out) {
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 9) {
        return ST_BAD_ARG;
    }
    size_t start = text[0] == '-' ? (size_t)1 : (size_t)0;
    if (start == length) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (size_t index = start; index < length; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (int64_t)(text[index] - '0');
    }
    *out = text[0] == '-' ? -value : value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out) {
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool legal = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!legal) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->field_count; index++) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

static bool known_command(const char *word) {
    static const char *const names[] = {"REGISTER", "FEED", "ENHANCE", "METRICS",
                                        "FILTER", "ROLLBACK", "INSPECT"};
    for (size_t index = 0; index < sizeof(names) / sizeof(names[0]); index++) {
        if (strcmp(word, names[index]) == 0) {
            return true;
        }
    }
    return false;
}

void lex_parse_line(const char *text, ParsedLine *line) {
    memset(line, 0, sizeof(*line));
    const char *cursor = text;
    char word[MAX_VALUE_LEN];
    int status = lex_next_word(&cursor, word, sizeof(word));
    if (status == 0) {
        strcpy(line->error, "EMPTY");
        return;
    }
    if (status < 0) {
        strcpy(line->error, "SYNTAX");
        return;
    }
    if (strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0) {
        strcpy(line->command, "EXIT");
        return;
    }
    if (!known_command(word)) {
        strcpy(line->error, "UNKNOWN_CMD");
        return;
    }
    strcpy(line->command, word);
    while ((status = lex_next_word(&cursor, word, sizeof(word))) == 1) {
        if (line->field_count >= MAX_FIELDS) {
            strcpy(line->error, "SYNTAX");
            return;
        }
        char *equals = strchr(word, '=');
        if (equals == NULL || equals == word || equals[1] == '\0') {
            strcpy(line->error, "SYNTAX");
            return;
        }
        if (strchr(equals + 1, '=') != NULL) {
            strcpy(line->error, "SYNTAX");
            return;
        }
        *equals = '\0';
        const char *key = word;
        const char *value = equals + 1;
        if (strlen(key) > MAX_ID_LEN || strlen(value) >= MAX_VALUE_LEN) {
            strcpy(line->error, "SYNTAX");
            return;
        }
        for (int index = 0; index < line->field_count; index++) {
            if (strcmp(line->keys[index], key) == 0) {
                strcpy(line->error, "SYNTAX");
                return;
            }
        }
        strcpy(line->keys[line->field_count], key);
        strcpy(line->values[line->field_count], value);
        line->field_count++;
    }
    if (status < 0) {
        strcpy(line->error, "SYNTAX");
    }
}
