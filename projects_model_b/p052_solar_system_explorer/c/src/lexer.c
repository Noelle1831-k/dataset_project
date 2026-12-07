#include "common.h"

static void copy_upper(char *destination, const char *source, size_t maximum) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < maximum) {
        destination[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    destination[index] = '\0';
}

StatusCode lex_tokenize(const char *line, Parsed *parsed) {
    const char *cursor = line;
    char word[64];
    parsed->count = 0;
    parsed->command[0] = '\0';
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor == '\0') return ST_OK;
    size_t length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= sizeof(word)) return ST_SYNTAX;
        word[length++] = *cursor++;
    }
    word[length] = '\0';
    copy_upper(parsed->command, word, sizeof(parsed->command));
    while (true) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(word)) return ST_SYNTAX;
            word[length++] = *cursor++;
        }
        word[length] = '\0';
        if (parsed->count >= OPT_MAX) return ST_SYNTAX;
        const char *equals = strchr(word, '=');
        if (equals == NULL || equals == word || equals[1] == '\0' || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equals - word);
        if (key_length + 1 >= OPT_KEY_MAX || strlen(equals + 1) + 1 >= OPT_VALUE_MAX) return ST_SYNTAX;
        Option *option = &parsed->options[parsed->count];
        for (size_t letter = 0; letter < key_length; ++letter) {
            option->key[letter] = (char)tolower((unsigned char)word[letter]);
        }
        option->key[key_length] = '\0';
        strcpy(option->value, equals + 1);
        for (int prior = 0; prior < parsed->count; ++prior) {
            if (strcmp(parsed->options[prior].key, parsed->options[parsed->count].key) == 0) return ST_SYNTAX;
        }
        ++parsed->count;
    }
    return ST_OK;
}

const Option *lex_option(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->count; ++index) {
        if (strcmp(parsed->options[index].key, key) == 0) return &parsed->options[index];
    }
    return NULL;
}

StatusCode lex_allow_only(const Parsed *parsed, const char *const *allowed, size_t count) {
    for (int index = 0; index < parsed->count; ++index) {
        bool known = false;
        for (size_t slot = 0; slot < count; ++slot) {
            if (strcmp(parsed->options[index].key, allowed[slot]) == 0) known = true;
        }
        if (!known) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_int(const Parsed *parsed, const char *key, i64 low, i64 high,
                   i64 fallback, bool has_fallback, i64 *out) {
    const Option *option = lex_option(parsed, key);
    if (option == NULL) {
        if (!has_fallback) return ST_BAD_ARG;
        *out = fallback;
        return ST_OK;
    }
    char *end = NULL;
    const i64 value = (i64)strtoll(option->value, &end, 10);
    if (end == option->value || *end != '\0' || value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_text(const Parsed *parsed, const char *key, size_t maximum, const char **out) {
    const Option *option = lex_option(parsed, key);
    if (option == NULL || option->value[0] == '\0' || strlen(option->value) > maximum) return ST_BAD_ARG;
    *out = option->value;
    return ST_OK;
}

StatusCode lex_enum(const Parsed *parsed, const char *key, const char *const *allowed,
                    size_t count, size_t maximum, const char **out) {
    StatusCode status = lex_text(parsed, key, maximum, out);
    if (status != ST_OK) return status;
    for (size_t index = 0; index < count; ++index) {
        if (strcmp(*out, allowed[index]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode lex_mission_id(const Parsed *parsed, char out[9]) {
    const char *value = NULL;
    StatusCode status = lex_text(parsed, "id", 8, &value);
    if (status != ST_OK) return status;
    for (size_t index = 0; value[index] != '\0'; ++index) {
        if (!((value[index] >= 'A' && value[index] <= 'Z') ||
              (value[index] >= '0' && value[index] <= '9'))) return ST_BAD_ARG;
    }
    strcpy(out, value);
    return ST_OK;
}
