#include "app.h"

void trim_line(char *line) {
    size_t start = 0;
    size_t length = strlen(line);
    while (start < length) {
        char ch = line[start];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        start += 1;
    }
    size_t end = length;
    while (end > start) {
        char ch = line[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        end -= 1;
    }
    size_t write = 0;
    size_t index = start;
    while (index < end) {
        line[write] = line[index];
        write += 1;
        index += 1;
    }
    line[write] = '\0';
}

int split_line(char *line, char *items[], int max_items) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count >= max_items) {
            return max_items + 1;
        }
        items[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_int(const char *text, int low, int high, int *out) {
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
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 900000000000000000LL) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_event_args(char *items[], int count, Event *event) {
    if (count != 5) {
        return false;
    }
    if (!parse_int(items[1], 1, MAX_ID, &event->ident)) {
        return false;
    }
    if (!parse_int(items[2], 0, MAX_TIME, &event->start)) {
        return false;
    }
    if (!parse_int(items[3], 0, MAX_TIME, &event->end)) {
        return false;
    }
    if (!parse_int(items[4], 0, MAX_SCORE, &event->score)) {
        return false;
    }
    return event->start < event->end;
}
