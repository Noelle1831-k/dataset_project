#include "app.h"

#include <ctype.h>

static char upper_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return (char)(ch - 32);
    }
    return ch;
}

static char lower_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (char)(ch + 32);
    }
    return ch;
}

static void upper_text(const char *text, char *result, size_t size) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < size) {
        result[i] = upper_char(text[i]);
        i += 1;
    }
    result[i] = '\0';
}

int tokenize_line(const char *line, Tokens *tokens) {
    size_t position = 0;
    tokens->count = 0;
    while (line[position] != '\0') {
        while (line[position] != '\0' &&
               isspace((unsigned char)line[position])) {
            position += 1;
        }
        size_t start = position;
        while (line[position] != '\0' &&
               !isspace((unsigned char)line[position])) {
            position += 1;
        }
        if (start < position && tokens->count < MAX_TOKENS) {
            size_t length = position - start;
            if (length >= MAX_TOKEN_LEN) {
                length = MAX_TOKEN_LEN - 1;
            }
            memcpy(tokens->items[tokens->count], line + start, length);
            tokens->items[tokens->count][length] = '\0';
            tokens->count += 1;
        }
    }
    return tokens->count;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return 0;
    }
    char first = text[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int(const char *text, long long *value) {
    size_t position = 0;
    int sign = 1;
    long long number = 0;
    if (text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        position = 1;
    }
    if (text[position] == '\0') {
        return 0;
    }
    while (text[position] != '\0') {
        char ch = text[position];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        number = number * 10 + (ch - '0');
        position += 1;
    }
    *value = sign * number;
    return 1;
}

int parse_range(const char *text, int low, int high, int *value, const char **error) {
    long long number = 0;
    if (!parse_int(text, &number)) {
        *error = "ARG";
        return 0;
    }
    if (number < low || number > high) {
        *error = "RANGE";
        return 0;
    }
    *value = (int)number;
    *error = NULL;
    return 1;
}

int parse_field(const char *text, char *field) {
    size_t i = 0;
    char lowered[MAX_TOKEN_LEN];
    while (text[i] != '\0' && i + 1 < sizeof(lowered)) {
        lowered[i] = lower_char(text[i]);
        i += 1;
    }
    lowered[i] = '\0';
    if (strcmp(lowered, "tier") != 0 && strcmp(lowered, "enemy") != 0 &&
        strcmp(lowered, "skill") != 0 && strcmp(lowered, "time") != 0) {
        return 0;
    }
    strcpy(field, lowered);
    return 1;
}

void field_range(const char *field, int *low, int *high) {
    if (strcmp(field, "tier") == 0) {
        *low = 1;
        *high = 5;
    } else if (strcmp(field, "enemy") == 0 || strcmp(field, "skill") == 0) {
        *low = 1;
        *high = 1000;
    } else {
        *low = 1;
        *high = 300;
    }
}

int parse_command(const Tokens *tokens, char *command) {
    char name[MAX_TOKEN_LEN];
    int low = 0;
    int high = 0;
    if (tokens->count == 0) {
        return 0;
    }
    upper_text(tokens->items[0], name, sizeof(name));
    if (strcmp(name, "INIT") == 0) {
        high = 1;
    } else if (strcmp(name, "ADD") == 0) {
        low = 5;
        high = 5;
    } else if (strcmp(name, "UPDATE") == 0) {
        low = 3;
        high = 3;
    } else if (strcmp(name, "DELETE") == 0) {
        low = 1;
        high = 1;
    } else if (strcmp(name, "UNDO") == 0 || strcmp(name, "STATS") == 0 ||
               strcmp(name, "QUIT") == 0) {
        low = 0;
        high = 0;
    } else if (strcmp(name, "QUERY") == 0 || strcmp(name, "LIST") == 0 ||
               strcmp(name, "TOP") == 0) {
        low = 1;
        high = 1;
    } else {
        return 0;
    }
    int count = tokens->count - 1;
    if (count < low || count > high) {
        return 0;
    }
    strcpy(command, name);
    return 1;
}

int parse_tier_spec(const char *text, int *tier, const char **error) {
    char name[MAX_TOKEN_LEN];
    upper_text(text, name, sizeof(name));
    if (strcmp(name, "ALL") == 0) {
        *tier = 0;
        *error = NULL;
        return 1;
    }
    return parse_range(text, 1, 5, tier, error);
}
