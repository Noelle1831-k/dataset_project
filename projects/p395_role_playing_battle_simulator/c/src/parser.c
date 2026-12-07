#include "app.h"

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > ID_LEN) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_int_strict(const char *text, int low, int high, int *out) {
    const char *cursor = text;
    int negative = 0;
    if (*cursor == '-') {
        negative = 1;
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    if (*cursor == '0' && cursor[1] != '\0') {
        return 0;
    }
    long long value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        value = value * 10 + (*cursor - '0');
        if (value > 1000000) {
            return 0;
        }
        cursor += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_team(const char *text, int allow_all, char *out) {
    if (strcmp(text, "A") == 0 || strcmp(text, "B") == 0) {
        strcpy(out, text);
        return 1;
    }
    if (allow_all && strcmp(text, "ALL") == 0) {
        strcpy(out, text);
        return 1;
    }
    return 0;
}

int parse_status(const char *text, char *out) {
    if (strcmp(text, "ALIVE") == 0 || strcmp(text, "DEAD") == 0
        || strcmp(text, "ALL") == 0) {
        strcpy(out, text);
        return 1;
    }
    return 0;
}

const char *parse_add_args(char **tokens, int count, AddArgs *out) {
    if (count != 6) {
        return "ERR_ARG_COUNT";
    }
    if (!valid_id(tokens[0])) {
        return "ERR_ID";
    }
    char team[4];
    if (!parse_team(tokens[1], 0, team)) {
        return "ERR_TEAM";
    }
    if (!parse_int_strict(tokens[2], 1, 5000, &out->hp)) {
        return "ERR_VALUE";
    }
    if (!parse_int_strict(tokens[3], 0, 1000, &out->atk)) {
        return "ERR_VALUE";
    }
    if (!parse_int_strict(tokens[4], 0, 1000, &out->def)) {
        return "ERR_VALUE";
    }
    if (!parse_int_strict(tokens[5], 0, 1000, &out->spd)) {
        return "ERR_VALUE";
    }
    strcpy(out->id, tokens[0]);
    out->team = team[0];
    return NULL;
}

const char *parse_update_args(char **tokens, int count, UpdateArgs *out) {
    if (count != 3) {
        return "ERR_ARG_COUNT";
    }
    if (!valid_id(tokens[0])) {
        return "ERR_ID";
    }
    strcpy(out->id, tokens[0]);
    strcpy(out->field, tokens[1]);
    out->is_team = 0;
    out->number = 0;
    out->team = 'A';
    if (strcmp(tokens[1], "team") == 0) {
        char team[4];
        if (!parse_team(tokens[2], 0, team)) {
            return "ERR_TEAM";
        }
        out->is_team = 1;
        out->team = team[0];
    } else if (strcmp(tokens[1], "hp") == 0) {
        if (!parse_int_strict(tokens[2], 1, 5000, &out->number)) {
            return "ERR_VALUE";
        }
    } else if (strcmp(tokens[1], "atk") == 0
               || strcmp(tokens[1], "def") == 0
               || strcmp(tokens[1], "spd") == 0) {
        if (!parse_int_strict(tokens[2], 0, 1000, &out->number)) {
            return "ERR_VALUE";
        }
    } else {
        return "ERR_FIELD";
    }
    return NULL;
}

const char *parse_query_args(char **tokens, int count, QueryArgs *out) {
    if (count != 2) {
        return "ERR_ARG_COUNT";
    }
    if (!parse_team(tokens[0], 1, out->team)) {
        return "ERR_TEAM";
    }
    if (!parse_status(tokens[1], out->status)) {
        return "ERR_STATUS";
    }
    return NULL;
}

const char *parse_rank_args(char **tokens, int count, int *out) {
    if (count != 1) {
        return "ERR_ARG_COUNT";
    }
    if (!parse_int_strict(tokens[0], 1, 64, out)) {
        return "ERR_VALUE";
    }
    return NULL;
}

const char *parse_stats_args(char **tokens, int count, char *out) {
    if (count != 1) {
        return "ERR_ARG_COUNT";
    }
    if (!parse_team(tokens[0], 1, out)) {
        return "ERR_TEAM";
    }
    return NULL;
}
