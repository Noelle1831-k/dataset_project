#include "app.h"

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0' && count < max_tokens) {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length < MAX_TOKEN - 1) {
                tokens[count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_uint(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; text[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)text[index])) {
            return 0;
        }
        total = total * 10 + (text[index] - '0');
        if (total > INT_MAX) {
            return 0;
        }
    }
    *value = (int)total;
    return 1;
}

int require_arity(int count, int expected) {
    return count == expected;
}

void uppercase(char *text) {
    for (int index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}
