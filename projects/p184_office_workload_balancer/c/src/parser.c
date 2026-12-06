#include "app.h"

#include <ctype.h>

int split_line(char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_SIZE - 1) {
                tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

void upper_ascii(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
        index++;
    }
}

int parse_int(const char *token, int low, int high, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    long long number = 0;
    int index = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        number = number * 10 + (ch - '0');
        if (number > high) {
            return 0;
        }
        index++;
    }
    if (number < low) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int valid_token(const char *token) {
    if (token == NULL) {
        return 0;
    }
    int length = 0;
    while (token[length] != '\0') {
        unsigned char ch = (unsigned char)token[length];
        if (ch > 127) {
            return 0;
        }
        length++;
    }
    return length >= 1 && length <= TOKEN_LIMIT;
}

int validate_employee_args(char args[][TOKEN_SIZE], int count, Employee *record, char error[16]) {
    if (count != 4) {
        strcpy(error, "SYNTAX");
        return 0;
    }
    int emp_id = 0;
    int capacity = 0;
    if (!parse_int(args[0], 1, 1000000, &emp_id) ||
        !parse_int(args[3], 1, 100000, &capacity)) {
        strcpy(error, "ARG");
        return 0;
    }
    if (!valid_token(args[1]) || !valid_token(args[2])) {
        strcpy(error, "ARG");
        return 0;
    }
    memset(record, 0, sizeof(Employee));
    record->id = emp_id;
    record->capacity = capacity;
    strncpy(record->name, args[1], TOKEN_LIMIT);
    record->name[TOKEN_LIMIT] = '\0';
    strncpy(record->skill, args[2], TOKEN_LIMIT);
    record->skill[TOKEN_LIMIT] = '\0';
    return 1;
}

int validate_task_args(char args[][TOKEN_SIZE], int count, Task *record, char error[16]) {
    if (count != 5) {
        strcpy(error, "SYNTAX");
        return 0;
    }
    int task_id = 0;
    int effort = 0;
    int priority = 0;
    if (!parse_int(args[0], 1, 1000000, &task_id) ||
        !parse_int(args[3], 1, 100000, &effort) ||
        !parse_int(args[4], 1, 5, &priority)) {
        strcpy(error, "ARG");
        return 0;
    }
    if (!valid_token(args[1]) || !valid_token(args[2])) {
        strcpy(error, "ARG");
        return 0;
    }
    memset(record, 0, sizeof(Task));
    record->id = task_id;
    record->effort = effort;
    record->priority = priority;
    record->status = TASK_PENDING;
    record->emp = 0;
    strncpy(record->project, args[1], TOKEN_LIMIT);
    record->project[TOKEN_LIMIT] = '\0';
    strncpy(record->skill, args[2], TOKEN_LIMIT);
    record->skill[TOKEN_LIMIT] = '\0';
    return 1;
}

int parse_task_id(char args[][TOKEN_SIZE], int count, int *task_id, char error[16]) {
    if (count != 1) {
        strcpy(error, "SYNTAX");
        return 0;
    }
    if (!parse_int(args[0], 1, 1000000, task_id)) {
        strcpy(error, "ARG");
        return 0;
    }
    return 1;
}
