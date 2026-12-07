#include "app.h"

#include <ctype.h>

int split_line(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            return -1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int parse_integer(const char *text, int low, int high, int *value) {
    long long number = 0;
    int index = 0;
    int negative = 0;
    if (text == NULL || text[0] == '\0' || text[0] == '+') {
        return 0;
    }
    if (text[0] == '-') {
        if (text[1] == '\0') {
            return 0;
        }
        negative = 1;
        index = 1;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000LL) {
            return 0;
        }
        index++;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int valid_word(const char *text, int maximum) {
    int length = 0;
    if (text == NULL) {
        return 0;
    }
    while (text[length] != '\0') {
        if (length >= maximum) {
            return 0;
        }
        char ch = text[length];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        length++;
    }
    return length > 0;
}

int valid_condition(const char *text) {
    return strcmp(text, "CARDIAC") == 0 || strcmp(text, "ORTHO") == 0 ||
           strcmp(text, "NEURO") == 0 || strcmp(text, "PULMONARY") == 0 ||
           strcmp(text, "METABOLIC") == 0;
}

int parse_exercise(char **tokens, int count, Exercise *exercise) {
    int id = 0;
    int difficulty = 0;
    int reps = 0;
    int minutes = 0;
    if (count != 7 || !parse_integer(tokens[1], 1, 1000000, &id) ||
        !valid_word(tokens[2], 32) || !valid_condition(tokens[3]) ||
        !parse_integer(tokens[4], 1, 5, &difficulty) ||
        !parse_integer(tokens[5], 1, 500, &reps) ||
        !parse_integer(tokens[6], 1, 120, &minutes)) {
        return 0;
    }
    memset(exercise, 0, sizeof(Exercise));
    exercise->id = id;
    strncpy(exercise->name, tokens[2], WORD_SIZE - 1);
    strncpy(exercise->condition, tokens[3], CONDITION_SIZE - 1);
    exercise->difficulty = difficulty;
    exercise->target_reps = reps;
    exercise->target_minutes = minutes;
    return 1;
}
