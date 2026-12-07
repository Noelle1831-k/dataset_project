#include "common.h"

static char ascii_upper(char ch) {
    return (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
}

static char ascii_lower(char ch) {
    return (ch >= 'A' && ch <= 'Z') ? (char)(ch - 'A' + 'a') : ch;
}

static bool ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool lex_parse(const char *line, LexCommand *command, Error *error) {
    const char *cursor = line;
    size_t length;
    command->argc = 0;
    command->verb[0] = '\0';
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return true;
    }
    length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= sizeof(command->verb)) {
            err_set(error, "SYNTAX");
            return false;
        }
        command->verb[length++] = ascii_upper(*cursor++);
    }
    command->verb[length] = '\0';
    while (*cursor != '\0') {
        char token[128];
        char key[16];
        size_t token_length = 0;
        size_t key_length = 0;
        char *equal;
        int slot;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (token_length + 1 >= sizeof(token)) {
                err_set(error, "SYNTAX");
                return false;
            }
            token[token_length++] = *cursor++;
        }
        token[token_length] = '\0';
        equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL ||
            equal == token || equal[1] == '\0') {
            err_set(error, "SYNTAX");
            return false;
        }
        while (token + key_length < equal) {
            char ch = token[key_length];
            if (!ascii_letter(ch) || key_length + 1 >= sizeof(key)) {
                err_set(error, "KEY");
                return false;
            }
            key[key_length] = ascii_lower(ch);
            key_length += 1;
        }
        key[key_length] = '\0';
        if (strlen(equal + 1) >= sizeof(command->args[0].value)) {
            err_set(error, "VALUE");
            return false;
        }
        if (command->argc >= DC_MAX_ARGS) {
            err_set(error, "ARG");
            return false;
        }
        for (slot = 0; slot < command->argc; slot += 1) {
            if (strcmp(command->args[slot].key, key) == 0) {
                err_set(error, "KEY");
                return false;
            }
        }
        snprintf(command->args[command->argc].key,
                 sizeof(command->args[command->argc].key), "%s", key);
        snprintf(command->args[command->argc].value,
                 sizeof(command->args[command->argc].value), "%s", equal + 1);
        command->argc += 1;
    }
    return true;
}

const char *lex_get(const LexCommand *command, const char *key) {
    int index;
    for (index = 0; index < command->argc; index += 1) {
        if (strcmp(command->args[index].key, key) == 0) {
            return command->args[index].value;
        }
    }
    return NULL;
}

bool lex_required(const LexCommand *command, const char *key,
                  const char **value, Error *error) {
    const char *found = lex_get(command, key);
    if (found == NULL) {
        err_set(error, "VALUE");
        return false;
    }
    *value = found;
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high,
                    int64_t *value, Error *error) {
    size_t index = text[0] == '-' ? 1 : 0;
    int64_t parsed;
    if (text[0] == '\0' || index == strlen(text)) {
        err_set(error, "VALUE");
        return false;
    }
    while (text[index] != '\0') {
        if (!ascii_digit(text[index])) {
            err_set(error, "VALUE");
            return false;
        }
        index += 1;
    }
    parsed = strtoll(text, NULL, 10);
    if (parsed < low || parsed > high) {
        err_set(error, "VALUE");
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_optional_int(const LexCommand *command, const char *key,
                      int64_t fallback, int64_t low, int64_t high,
                      int64_t *value, Error *error) {
    const char *text = lex_get(command, key);
    if (text == NULL) {
        *value = fallback;
        return true;
    }
    return lex_decode_int(text, low, high, value, error);
}

bool lex_id(const char *text, char out[DC_ID_MAX + 1], Error *error) {
    size_t index;
    size_t length = strlen(text);
    if (length < 1 || length > DC_ID_MAX) {
        err_set(error, "ID");
        return false;
    }
    for (index = 0; index < length; index += 1) {
        char ch = ascii_lower(text[index]);
        if (!(ascii_letter(ch) || ascii_digit(ch) || ch == '_' || ch == '-')) {
            err_set(error, "ID");
            return false;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return true;
}

bool lex_name(const char *text, char out[DC_NAME_MAX + 1], Error *error) {
    size_t index;
    size_t length = strlen(text);
    if (length < 1 || length > DC_NAME_MAX) {
        err_set(error, "NAME");
        return false;
    }
    for (index = 0; index < length; index += 1) {
        char ch = text[index];
        if (!(ascii_letter(ch) || ascii_digit(ch) || ch == '_' || ch == '-' || ch == '.')) {
            err_set(error, "NAME");
            return false;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return true;
}

bool lex_group(const char *text, char *out, Error *error) {
    char group;
    if (strlen(text) != 1) {
        err_set(error, "GROUP");
        return false;
    }
    group = ascii_upper(text[0]);
    if (group != 'X' && group != 'Y' && group != 'Z') {
        err_set(error, "GROUP");
        return false;
    }
    *out = group;
    return true;
}

bool lex_method(const char *text, char out[16], Error *error) {
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length >= 16) {
        err_set(error, "METHOD");
        return false;
    }
    for (index = 0; index < length; index += 1) {
        out[index] = ascii_lower(text[index]);
    }
    out[length] = '\0';
    if (strcmp(out, "pearson") != 0 && strcmp(out, "spearman") != 0) {
        err_set(error, "METHOD");
        return false;
    }
    return true;
}

bool lex_reject_unknown(const LexCommand *command,
                        const char *const allowed[], size_t allowed_count,
                        Error *error) {
    int index;
    size_t slot;
    for (index = 0; index < command->argc; index += 1) {
        bool known = false;
        for (slot = 0; slot < allowed_count; slot += 1) {
            if (strcmp(command->args[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            err_set(error, "ARG");
            return false;
        }
    }
    return true;
}
