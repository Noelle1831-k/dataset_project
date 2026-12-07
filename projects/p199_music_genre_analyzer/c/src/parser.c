#include "app.h"

static const char *GENRES[] = {"classical", "electronic", "jazz", "pop", "rock"};
static const char *COMMANDS[] = {"ADD", "UPDATE", "DEL", "UNDO", "PREDICT", "RANK", "STATS"};

int tokenize_line(char *line, char **tokens, int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < capacity) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_int_text(const char *text, long long *value) {
    int index = 0;
    bool negative = false;
    long long result = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        result = result * 10 + (ch - '0');
        index += 1;
    }
    *value = negative ? -result : result;
    return 1;
}

int parse_id(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int_text(text, &parsed) || parsed < 1 || parsed > 999999) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_field(const char *text, int low, int high, int *value) {
    long long parsed = 0;
    if (!parse_int_text(text, &parsed) || parsed < low || parsed > high) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_track_args(char **args, int nargs, int *fields) {
    int lows[] = {40, 0, 0, 0, 1000};
    int highs[] = {220, 100, 100, 100, 1200000};
    int index = 0;
    if (nargs != 6 || !parse_id(args[0], &fields[0])) {
        return 0;
    }
    for (index = 0; index < 5; index += 1) {
        if (!parse_field(args[index + 1], lows[index], highs[index],
                         &fields[index + 1])) {
            return 0;
        }
    }
    return 1;
}

int parse_genre(const char *text, char *canonical) {
    int index = 0;
    for (index = 0; index < 5; index += 1) {
        if (strcmp(text, GENRES[index]) == 0) {
            strcpy(canonical, GENRES[index]);
            return 1;
        }
    }
    return 0;
}

int command_name(char **tokens, int ntokens, char *name) {
    int index = 0;
    if (ntokens <= 0) {
        return 0;
    }
    strncpy(name, tokens[0], 15);
    name[15] = '\0';
    for (index = 0; name[index] != '\0'; index += 1) {
        name[index] = (char)toupper((unsigned char)name[index]);
    }
    for (index = 0; index < 7; index += 1) {
        if (strcmp(name, COMMANDS[index]) == 0) {
            return 1;
        }
    }
    return 0;
}
