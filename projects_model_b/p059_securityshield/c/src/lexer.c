#include "common.h"

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= MAX_TOKEN - 1) {
                return -1;
            }
            tokens[count][length] = *cursor;
            length++;
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

StatusCode lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    if (token[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (token[0] == '0' && token[1] != '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > high) {
            return ST_BAD_ARG;
        }
    }
    if (value < low) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_options(char tokens[][MAX_TOKEN], int count, OptionList *list) {
    list->count = 0;
    for (int index = 0; index < count; index++) {
        const char *equal = strchr(tokens[index], '=');
        if (equal == NULL || equal == tokens[index] || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(equal - tokens[index]);
        size_t value_length = strlen(equal + 1);
        if (key_length >= MAX_OPTION_KEY || value_length >= MAX_OPTION_VALUE ||
            list->count >= MAX_OPTIONS) {
            return ST_BAD_ARG;
        }
        Option *option = &list->items[list->count];
        memcpy(option->key, tokens[index], key_length);
        option->key[key_length] = '\0';
        memcpy(option->value, equal + 1, value_length);
        option->value[value_length] = '\0';
        if (lex_option(list, option->key) != NULL && list->count > 0) {
            const Option *existing = lex_option(list, option->key);
            if (existing != option) {
                return ST_BAD_ARG;
            }
        }
        list->count++;
    }
    return ST_OK;
}

const Option *lex_option(const OptionList *list, const char *key) {
    for (int index = 0; index < list->count; index++) {
        if (strcmp(list->items[index].key, key) == 0) {
            return &list->items[index];
        }
    }
    return NULL;
}
