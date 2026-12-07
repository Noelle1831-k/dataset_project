#include "app.h"

static int copy_field(char *destination, const char *source, int limit) {
    size_t length = strlen(source);
    if (length < 1 || length > (size_t)limit) {
        return 0;
    }
    memcpy(destination, source, length + 1);
    return 1;
}

void tokenize(const char *line, TokenList *tokens) {
    memset(tokens, 0, sizeof(TokenList));
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            tokens->overflow = 1;
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length >= MAX_TOKEN_LEN - 1) {
                tokens->overflow = 1;
                return;
            }
            tokens->items[tokens->count][length] = line[index];
            length += 1;
            index += 1;
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
}

int parse_integer(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (size_t index = start; token[index] != '\0'; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return 0;
        }
    }
    char *end = NULL;
    long long parsed = strtoll(token, &end, 10);
    if (end == token || *end != '\0') {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_identifier(const char *token, int limit) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t length = strlen(token);
    if (length > (size_t)limit) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char character = token[index];
        int digit = character >= '0' && character <= '9';
        int upper = character >= 'A' && character <= 'Z';
        int lower = character >= 'a' && character <= 'z';
        int separator = character == '_' || character == '-';
        if (!(digit || upper || lower || separator)) {
            return 0;
        }
    }
    return 1;
}

static int valid_range(const char *text, size_t start, size_t length) {
    if (length < 1 || length > MAX_LABEL_LEN) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char character = text[start + index];
        int digit = character >= '0' && character <= '9';
        int upper = character >= 'A' && character <= 'Z';
        int lower = character >= 'a' && character <= 'z';
        int separator = character == '_' || character == '-';
        if (!(digit || upper || lower || separator)) {
            return 0;
        }
    }
    return 1;
}

int parse_tags(const char *raw, char tags[][MAX_LABEL_LEN + 1],
               int *tag_count, char *error) {
    *tag_count = 0;
    if (strcmp(raw, "-") == 0) {
        return 1;
    }
    int parts = 1;
    for (size_t index = 0; raw[index] != '\0'; index += 1) {
        if (raw[index] == ',') {
            parts += 1;
        }
    }
    if (parts > MAX_TAGS) {
        strcpy(error, "RANGE");
        return 0;
    }
    size_t start = 0;
    while (1) {
        size_t end = start;
        while (raw[end] != '\0' && raw[end] != ',') {
            end += 1;
        }
        size_t length = end - start;
        if (!valid_range(raw, start, length)) {
            strcpy(error, "INPUT");
            return 0;
        }
        char part[MAX_LABEL_LEN + 1];
        memcpy(part, raw + start, length);
        part[length] = '\0';
        for (int index = 0; index < *tag_count; index += 1) {
            if (strcmp(tags[index], part) == 0) {
                strcpy(error, "DUP_TAG");
                return 0;
            }
        }
        strcpy(tags[*tag_count], part);
        *tag_count += 1;
        if (raw[end] == '\0') {
            break;
        }
        start = end + 1;
    }
    return 1;
}

void parse_asset_fields(const TokenList *tokens, int weight_index,
                        AssetFields *fields) {
    memset(fields, 0, sizeof(AssetFields));
    if (tokens->count != 4) {
        strcpy(fields->error, "ARGS");
        return;
    }
    const char *weight_raw = tokens->items[2];
    const char *asset_id = tokens->items[0];
    const char *category = tokens->items[1];
    if (weight_index != 1) {
        weight_raw = tokens->items[1];
        category = tokens->items[2];
    }
    if (!valid_identifier(asset_id, MAX_ID_LEN)) {
        strcpy(fields->error, "INPUT");
        return;
    }
    if (!valid_identifier(category, MAX_LABEL_LEN)) {
        strcpy(fields->error, "INPUT");
        return;
    }
    if (!copy_field(fields->asset_id, asset_id, MAX_ID_LEN) ||
        !copy_field(fields->category, category, MAX_LABEL_LEN)) {
        strcpy(fields->error, "INPUT");
        return;
    }
    long long weight = 0;
    if (!parse_integer(weight_raw, &weight)) {
        strcpy(fields->error, "WEIGHT");
        return;
    }
    if (weight < 0 || weight > MAX_WEIGHT) {
        strcpy(fields->error, "RANGE");
        return;
    }
    if (!parse_tags(tokens->items[3], fields->tags, &fields->tag_count,
                    fields->error)) {
        return;
    }
    fields->weight = (int)weight;
    fields->ok = 1;
}
