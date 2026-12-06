#include "app.h"

static const char ID_CHARS[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

int parser_tokenize(char *line, char **tokens, int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count < capacity) {
            tokens[count] = token;
            count += 1;
        }
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parser_valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        if (strchr(ID_CHARS, token[index]) == NULL) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parser_valid_name(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 24) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        if (strchr(ID_CHARS, token[index]) == NULL) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parser_int(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
        if (token[index] == '\0') {
            return 0;
        }
    }
    long long value = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return 0;
        }
        index += 1;
    }
    *out = (int)(sign * value);
    return 1;
}

int parser_in_range(const char *token, int low, int high, int *out) {
    int value = 0;
    if (!parser_int(token, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int parser_profile(char **args, int argc, Profile *out, const char **error) {
    if (argc != 4) {
        *error = "ARG_COUNT";
        return 0;
    }
    if (!parser_valid_id(args[0])) {
        *error = "INVALID_ID";
        return 0;
    }
    if (!parser_in_range(args[1], 1, 10, &out->level)) {
        *error = "INVALID_LEVEL";
        return 0;
    }
    if (strcmp(args[2], "strength") != 0 && strcmp(args[2], "cardio") != 0 &&
        strcmp(args[2], "mobility") != 0 && strcmp(args[2], "loss") != 0) {
        *error = "INVALID_GOAL";
        return 0;
    }
    if (!parser_in_range(args[3], 15, 180, &out->minutes)) {
        *error = "INVALID_MINUTES";
        return 0;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->uid, args[0]);
    strcpy(out->goal, args[2]);
    int level = 0;
    int minutes = 0;
    parser_in_range(args[1], 1, 10, &level);
    parser_in_range(args[3], 15, 180, &minutes);
    out->level = level;
    out->minutes = minutes;
    return 1;
}

int parser_add(char **args, int argc, Exercise *out, const char **error) {
    if (argc != 5) {
        *error = "ARG_COUNT";
        return 0;
    }
    if (!parser_valid_id(args[0])) {
        *error = "INVALID_ID";
        return 0;
    }
    if (!parser_valid_name(args[1])) {
        *error = "INVALID_NAME";
        return 0;
    }
    if (strcmp(args[2], "strength") != 0 && strcmp(args[2], "cardio") != 0 &&
        strcmp(args[2], "mobility") != 0) {
        *error = "INVALID_CATEGORY";
        return 0;
    }
    int intensity = 0;
    int duration = 0;
    if (!parser_in_range(args[3], 1, 10, &intensity)) {
        *error = "INVALID_INTENSITY";
        return 0;
    }
    if (!parser_in_range(args[4], 5, 120, &duration)) {
        *error = "INVALID_DURATION";
        return 0;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->eid, args[0]);
    strcpy(out->name, args[1]);
    strcpy(out->category, args[2]);
    out->intensity = intensity;
    out->duration = duration;
    return 1;
}

int parser_log(char **args, int argc, Log *out, const char **error) {
    if (argc != 4) {
        *error = "ARG_COUNT";
        return 0;
    }
    if (!parser_valid_id(args[0]) || !parser_valid_id(args[1])) {
        *error = "INVALID_ID";
        return 0;
    }
    int day = 0;
    int minutes = 0;
    if (!parser_in_range(args[2], 1, 366, &day)) {
        *error = "INVALID_DAY";
        return 0;
    }
    if (!parser_in_range(args[3], 1, 240, &minutes)) {
        *error = "INVALID_MINUTES";
        return 0;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->uid, args[0]);
    strcpy(out->eid, args[1]);
    out->day = day;
    out->minutes = minutes;
    return 1;
}

int parser_list(char **args, int argc, ListQuery *out, const char **error) {
    if (argc != 2) {
        *error = "ARG_COUNT";
        return 0;
    }
    if (!parser_valid_id(args[0])) {
        *error = "INVALID_ID";
        return 0;
    }
    if (strcmp(args[1], "all") != 0 && strcmp(args[1], "strength") != 0 &&
        strcmp(args[1], "cardio") != 0 && strcmp(args[1], "mobility") != 0) {
        *error = "INVALID_CATEGORY";
        return 0;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->uid, args[0]);
    strcpy(out->category, args[1]);
    return 1;
}
