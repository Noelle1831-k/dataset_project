#include "common.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static bool alpha_word(const char *text) {
    int index = 0;
    if (text[0] == '\0') {
        return false;
    }
    while (text[index] != '\0') {
        int ch = text[index];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
            return false;
        }
        index += 1;
    }
    return true;
}

static int lookup_arg(const LexLine *line, const char *key) {
    int index;
    for (index = 0; index < line->argc; index += 1) {
        if (strcmp(line->args[index].key, key) == 0) {
            return index;
        }
    }
    return -1;
}

int lex_tokenize(const char *line, LexLine *out) {
    char text[1024];
    size_t length = strlen(line);
    size_t pos = 0;
    size_t used;
    while (length > 0 && is_space(line[length - 1])) {
        length -= 1;
    }
    if (length == 0) {
        return 0;
    }
    if (length >= sizeof(text)) {
        return -1;
    }
    memcpy(text, line, length);
    text[length] = '\0';
    while (pos < length && is_space(text[pos])) {
        pos += 1;
    }
    out->argc = 0;
    used = 0;
    while (pos < length && !is_space(text[pos]) && used < sizeof(out->command) - 1) {
        out->command[used++] = (char)toupper((unsigned char)text[pos++]);
    }
    out->command[used] = '\0';
    if (!alpha_word(out->command) || (pos < length && !is_space(text[pos]))) {
        return -1;
    }
    while (pos < length) {
        char token[LEX_VALUE_MAX + LEX_KEY_MAX + 2];
        size_t token_len = 0;
        int equals = 0;
        size_t split = 0;
        while (pos < length && is_space(text[pos])) {
            pos += 1;
        }
        if (pos == length) {
            break;
        }
        while (pos < length && !is_space(text[pos]) && token_len < sizeof(token) - 1) {
            if (text[pos] == '=') {
                equals += 1;
                split = token_len;
            }
            token[token_len++] = text[pos++];
        }
        token[token_len] = '\0';
        if (equals != 1 || out->argc >= LEX_MAX_ARGS) {
            return -1;
        }
        if (split == 0 || split + 1 >= token_len) {
            return -1;
        }
        LexArg *arg = &out->args[out->argc];
        if (split >= LEX_KEY_MAX || token_len - split - 1 >= LEX_VALUE_MAX) {
            return -1;
        }
        for (used = 0; used < split; used += 1) {
            arg->key[used] = (char)tolower((unsigned char)token[used]);
        }
        arg->key[split] = '\0';
        memcpy(arg->value, token + split + 1, token_len - split - 1);
        arg->value[token_len - split - 1] = '\0';
        if (!alpha_word(arg->key) || arg->value[0] == '\0') {
            return -1;
        }
        for (used = 0; used < (size_t)out->argc; used += 1) {
            if (strcmp(out->args[used].key, arg->key) == 0) {
                return -1;
            }
        }
        out->argc += 1;
    }
    return 1;
}

int lex_int_arg(const LexLine *line, const char *key, int64_t fallback,
                int64_t low, int64_t high, int64_t *out) {
    int found = lookup_arg(line, key);
    const char *raw;
    size_t index;
    size_t first;
    int64_t value = 0;
    if (found < 0) {
        *out = fallback;
        return 0;
    }
    raw = line->args[found].value;
    if (raw[0] == '\0' || raw[0] == '+') {
        return -1;
    }
    first = raw[0] == '-' ? 1 : 0;
    if (raw[first] == '\0') {
        return -1;
    }
    if (strlen(raw) - first > 10) {
        return -1;
    }
    for (index = first; raw[index] != '\0'; index += 1) {
        if (raw[index] < '0' || raw[index] > '9') {
            return -1;
        }
        value = value * 10 + (raw[index] - '0');
    }
    if (raw[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return -1;
    }
    *out = value;
    return 0;
}

int lex_choice_arg(const LexLine *line, const char *key, const char *fallback,
                   const char *const *allowed, int allowed_count, char *out) {
    int found = lookup_arg(line, key);
    const char *raw = found < 0 ? fallback : line->args[found].value;
    size_t index;
    for (index = 0; raw[index] != '\0' && index < 15; index += 1) {
        out[index] = (char)tolower((unsigned char)raw[index]);
    }
    out[index] = '\0';
    for (index = 0; index < (size_t)allowed_count; index += 1) {
        if (strcmp(allowed[index], out) == 0) {
            return 0;
        }
    }
    return -1;
}

int lex_string_arg(const LexLine *line, const char *key, const char *fallback,
                   char *out, size_t capacity) {
    int found = lookup_arg(line, key);
    const char *raw = found < 0 ? fallback : line->args[found].value;
    if (raw[0] == '\0' || strlen(raw) >= capacity) {
        return -1;
    }
    strcpy(out, raw);
    return 0;
}

const char *lex_extra_key(const LexLine *line, const char *const *allowed, int allowed_count) {
    int index;
    for (index = 0; index < line->argc; index += 1) {
        int check;
        for (check = 0; check < allowed_count; check += 1) {
            if (strcmp(line->args[index].key, allowed[check]) == 0) {
                break;
            }
        }
        if (check == allowed_count) {
            return line->args[index].key;
        }
    }
    return NULL;
}
