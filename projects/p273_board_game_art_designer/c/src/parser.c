#include "app.h"

void tokenize_line(char *line, Tokens *tokens) {
    tokens->count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (tokens->count >= MAX_TOKENS) {
            break;
        }
        tokens->items[tokens->count] = token;
        tokens->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
}

bool parse_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long magnitude = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (long long)(text[index] - '0');
        if (magnitude > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = magnitude * (long long)sign;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool normalize_kind(const char *text, char *out) {
    size_t index = 0;
    while (text[index] != '\0' && index < 7) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        out[index] = ch;
        index += 1;
    }
    out[index] = '\0';
    if (strcmp(out, "board") == 0 || strcmp(out, "card") == 0 ||
        strcmp(out, "token") == 0) {
        return true;
    }
    return false;
}

bool valid_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_NAME) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        if (!digit && !letter && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

static bool bad_arity(const Tokens *tokens, int expected, const char **error) {
    if (tokens->count != expected) {
        *error = "ERR SYNTAX";
        return true;
    }
    return false;
}

const char *parse_add(const Tokens *tokens, AddArgs *out) {
    const char *error = NULL;
    if (bad_arity(tokens, 7, &error)) {
        return error;
    }
    long long id = 0;
    if (!parse_int(tokens->items[1], &id) || !in_range(id, 1, MAX_ID)) {
        return "ERR ID";
    }
    if (!normalize_kind(tokens->items[2], out->kind)) {
        return "ERR KIND";
    }
    if (!valid_name(tokens->items[3])) {
        return "ERR ARG";
    }
    long long palette = 0;
    long long complexity = 0;
    long long layer = 0;
    if (!parse_int(tokens->items[4], &palette) ||
        !parse_int(tokens->items[5], &complexity) ||
        !parse_int(tokens->items[6], &layer)) {
        return "ERR ARG";
    }
    if (!in_range(palette, 1, 8) || !in_range(complexity, 0, 100) ||
        !in_range(layer, 0, 5)) {
        return "ERR ARG";
    }
    out->id = (int)id;
    strncpy(out->name, tokens->items[3], MAX_NAME);
    out->name[MAX_NAME] = '\0';
    out->palette = (int)palette;
    out->complexity = (int)complexity;
    out->layer = (int)layer;
    return NULL;
}

const char *parse_update(const Tokens *tokens, UpdateArgs *out) {
    const char *error = NULL;
    if (bad_arity(tokens, 5, &error)) {
        return error;
    }
    long long id = 0;
    if (!parse_int(tokens->items[1], &id) || !in_range(id, 1, MAX_ID)) {
        return "ERR ID";
    }
    long long palette = 0;
    long long complexity = 0;
    long long layer = 0;
    if (!parse_int(tokens->items[2], &palette) ||
        !parse_int(tokens->items[3], &complexity) ||
        !parse_int(tokens->items[4], &layer)) {
        return "ERR ARG";
    }
    if (!in_range(palette, 1, 8) || !in_range(complexity, 0, 100) ||
        !in_range(layer, 0, 5)) {
        return "ERR ARG";
    }
    out->id = (int)id;
    out->palette = (int)palette;
    out->complexity = (int)complexity;
    out->layer = (int)layer;
    return NULL;
}

const char *parse_query(const Tokens *tokens, QueryArgs *out) {
    const char *error = NULL;
    if (bad_arity(tokens, 4, &error)) {
        return error;
    }
    char lowered[8];
    if (!normalize_kind(tokens->items[1], lowered)) {
        size_t index = 0;
        while (tokens->items[1][index] != '\0' && index < 7) {
            char ch = tokens->items[1][index];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch - 'A' + 'a');
            }
            lowered[index] = ch;
            index += 1;
        }
        lowered[index] = '\0';
        if (strcmp(lowered, "all") != 0) {
            return "ERR KIND";
        }
        strcpy(out->kind, "all");
    } else {
        strcpy(out->kind, lowered);
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(tokens->items[2], &low) ||
        !parse_int(tokens->items[3], &high)) {
        return "ERR ARG";
    }
    if (!in_range(low, 0, 100) || !in_range(high, 0, 5)) {
        return "ERR ARG";
    }
    out->low = (int)low;
    out->high = (int)high;
    return NULL;
}

const char *parse_rank(const Tokens *tokens, RankArgs *out) {
    const char *error = NULL;
    if (bad_arity(tokens, 3, &error)) {
        return error;
    }
    char lowered[8];
    if (!normalize_kind(tokens->items[1], lowered)) {
        size_t index = 0;
        while (tokens->items[1][index] != '\0' && index < 7) {
            char ch = tokens->items[1][index];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch - 'A' + 'a');
            }
            lowered[index] = ch;
            index += 1;
        }
        lowered[index] = '\0';
        if (strcmp(lowered, "all") != 0) {
            return "ERR KIND";
        }
        strcpy(out->kind, "all");
    } else {
        strcpy(out->kind, lowered);
    }
    long long limit = 0;
    if (!parse_int(tokens->items[2], &limit)) {
        return "ERR ARG";
    }
    if (!in_range(limit, 1, 128)) {
        return "ERR ARG";
    }
    out->limit = (int)limit;
    return NULL;
}

const char *parse_undo(const Tokens *tokens, long long *count) {
    const char *error = NULL;
    if (bad_arity(tokens, 2, &error)) {
        return error;
    }
    if (!parse_int(tokens->items[1], count)) {
        return "ERR SYNTAX";
    }
    if (*count <= 0) {
        return "ERR ARG";
    }
    return NULL;
}
