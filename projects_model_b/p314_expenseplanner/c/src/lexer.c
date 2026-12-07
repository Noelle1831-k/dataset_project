#include "common.h"

bool lex_tokenize(const char *line, TokenList *tokens) {
    const char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            return false;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= MAX_TOKEN_LEN) {
                return false;
            }
            tokens->items[tokens->count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    size_t length = strlen(text);
    if (start >= length || length - start > 12) {
        return false;
    }
    int64_t value = 0;
    for (size_t index = start; index < length; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        value = value * 10 + (text[index] - '0');
    }
    *out = negative ? -value : value;
    return true;
}

bool lex_valid_period(const char *text) {
    if (strlen(text) != 7 || text[4] != '-') {
        return false;
    }
    for (int index = 0; index < 7; ++index) {
        if (index != 4 && (text[index] < '0' || text[index] > '9')) {
            return false;
        }
    }
    int year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 +
               (text[2] - '0') * 10 + (text[3] - '0');
    int month = (text[5] - '0') * 10 + (text[6] - '0');
    return year >= 2000 && year <= 2100 && month >= 1 && month <= 12;
}

bool lex_normalize_category(const char *text, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (!digit && !lower && !upper && ch != '_' && ch != '-') {
            return false;
        }
        out[index] = upper ? (char)(ch + 32) : ch;
    }
    out[length] = '\0';
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return low <= value && value <= high;
}

bool lex_parse_filter_options(TokenList *tokens, int start, FilterOptions *options,
                              const char **bad) {
    bool seen_category = false;
    bool seen_min = false;
    bool seen_max = false;
    bool seen_sort = false;
    bool seen_order = false;
    bool seen_limit = false;
    memset(options, 0, sizeof(*options));
    strcpy(options->sort, "id");
    strcpy(options->order, "asc");
    for (int index = start; index < tokens->count; ++index) {
        char *token = tokens->items[index];
        char *split = strchr(token, '=');
        if (split == NULL) {
            *bad = "SYNTAX";
            return false;
        }
        *split = '\0';
        char *key = token;
        char *value = split + 1;
        if (key[0] == '\0') {
            *bad = "SYNTAX";
            return false;
        }
        bool *seen = NULL;
        if (strcmp(key, "category") == 0) {
            seen = &seen_category;
        } else if (strcmp(key, "min") == 0) {
            seen = &seen_min;
        } else if (strcmp(key, "max") == 0) {
            seen = &seen_max;
        } else if (strcmp(key, "sort") == 0) {
            seen = &seen_sort;
        } else if (strcmp(key, "order") == 0) {
            seen = &seen_order;
        } else if (strcmp(key, "limit") == 0) {
            seen = &seen_limit;
        } else {
            *bad = key;
            return false;
        }
        if (*seen || value[0] == '\0') {
            *bad = key;
            return false;
        }
        *seen = true;
        if (strcmp(key, "category") == 0) {
            if (!lex_normalize_category(value, options->category)) {
                *bad = "category";
                return false;
            }
            options->has_category = true;
        } else if (strcmp(key, "min") == 0 || strcmp(key, "max") == 0 ||
                   strcmp(key, "limit") == 0) {
            int64_t number = 0;
            if (!lex_parse_int(value, &number)) {
                *bad = key;
                return false;
            }
            if (strcmp(key, "min") == 0) {
                options->has_min = true;
                options->min = number;
            } else if (strcmp(key, "max") == 0) {
                options->has_max = true;
                options->max = number;
            } else {
                options->has_limit = true;
                options->limit = number;
            }
        } else if (strcmp(key, "sort") == 0) {
            if (strcmp(value, "id") != 0 && strcmp(value, "amount") != 0 &&
                strcmp(value, "day") != 0) {
                *bad = "sort";
                return false;
            }
            strcpy(options->sort, value);
        } else {
            if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) {
                *bad = "order";
                return false;
            }
            strcpy(options->order, value);
        }
    }
    return true;
}
