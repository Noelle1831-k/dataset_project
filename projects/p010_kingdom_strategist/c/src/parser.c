#include "app.h"

#include <ctype.h>

static const char *UNIT_NAMES[UNIT_COUNT] = {"infantry", "archer", "cavalry", "siege"};
static const char *BUILD_NAMES[BUILDING_COUNT] = {"farm", "barracks", "market",
                                                  "quarry", "wall"};

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
        }
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    if (count > max_tokens) {
        return max_tokens;
    }
    return count;
}

bool parse_int(const char *text, int *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long total = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        total = total * 10 + (text[index] - '0');
        if (total > 2000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = (int)(sign * total);
    return true;
}

int unit_index(const char *name) {
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        if (strcmp(name, UNIT_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int building_index(const char *name) {
    for (int index = 0; index < BUILDING_COUNT; index += 1) {
        if (strcmp(name, BUILD_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

bool is_quit(char **tokens, int count) {
    return count == 1 && strcmp(tokens[0], "QUIT") == 0;
}
