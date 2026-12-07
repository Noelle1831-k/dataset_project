#include "common.h"

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int lex_tokenize(const char *line, char parts[][TOKEN_CAP], int cap) {
    size_t index = 0;
    int count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            ++index;
        }
        if (line[index] == '\0') {
            break;
        }
        if (count >= cap) {
            return -1;
        }
        size_t start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            ++index;
        }
        size_t length = index - start;
        if (length >= TOKEN_CAP) {
            return -1;
        }
        memcpy(parts[count], line + start, length);
        parts[count][length] = '\0';
        ++count;
    }
    return count;
}

int lex_find(const Pair *args, int count, const char *key) {
    int index = 0;
    while (index < count) {
        if (strcmp(args[index].key, key) == 0) {
            return index;
        }
        ++index;
    }
    return -1;
}

int lex_parse_pairs(char parts[][TOKEN_CAP], int count, Pair *args, int cap) {
    int used = 0;
    int index = 0;
    while (index < count) {
        char *token = parts[index];
        char *at = strchr(token, '=');
        if (at == NULL || at == token || at[1] == '\0' || strchr(at + 1, '=') != NULL) {
            return -1;
        }
        size_t key_length = (size_t)(at - token);
        if (key_length >= KEY_CAP || used >= cap) {
            return -1;
        }
        int duplicate = 0;
        int prior = 0;
        while (prior < used) {
            if (strlen(args[prior].key) == key_length &&
                strncmp(args[prior].key, token, key_length) == 0) {
                duplicate = 1;
            }
            ++prior;
        }
        if (duplicate) {
            return -1;
        }
        memset(args[used].key, 0, KEY_CAP);
        memset(args[used].value, 0, TOKEN_CAP);
        memcpy(args[used].key, token, key_length);
        strncpy(args[used].value, at + 1, TOKEN_CAP - 1);
        ++used;
        ++index;
    }
    return used;
}

bool lex_parse_int(const char *value, int64_t *out) {
    size_t length = strlen(value);
    if (length == 0 || length > 9) {
        return false;
    }
    int64_t number = 0;
    size_t index = 0;
    while (index < length) {
        if (!is_digit_char(value[index])) {
            return false;
        }
        number = number * 10 + (value[index] - '0');
        ++index;
    }
    if (number > MAX_INT) {
        return false;
    }
    *out = number;
    return true;
}

bool lex_name(const char *value) {
    size_t length = strlen(value);
    if (length == 0 || length > 16) {
        return false;
    }
    char first = value[0];
    if (!((first >= 'a' && first <= 'z') || is_digit_char(first))) {
        return false;
    }
    size_t index = 1;
    while (index < length) {
        char ch = value[index];
        if (!((ch >= 'a' && ch <= 'z') || is_digit_char(ch) || ch == '_' || ch == '-')) {
            return false;
        }
        ++index;
    }
    return true;
}

bool lex_terrain(const char *value) {
    return strcmp(value, "plain") == 0 || strcmp(value, "forest") == 0 ||
           strcmp(value, "hills") == 0 || strcmp(value, "marsh") == 0;
}

bool lex_sort(const char *value) {
    return strcmp(value, "id") == 0 || strcmp(value, "troops") == 0 ||
           strcmp(value, "terrain") == 0 || strcmp(value, "realm") == 0;
}

bool lex_status(const char *value) {
    return strcmp(value, "home") == 0 || strcmp(value, "destroyed") == 0;
}

int lex_accept(const Pair *args, int count, const char *const *allowed, int nallowed,
               const char *const *required, int nrequired) {
    int index = 0;
    while (index < nrequired) {
        if (lex_find(args, count, required[index]) < 0) {
            return 0;
        }
        ++index;
    }
    index = 0;
    while (index < count) {
        int allowed_index = 0;
        bool found = false;
        while (allowed_index < nallowed) {
            if (strcmp(args[index].key, allowed[allowed_index]) == 0) {
                found = true;
                break;
            }
            ++allowed_index;
        }
        if (!found) {
            return 0;
        }
        ++index;
    }
    return 1;
}
