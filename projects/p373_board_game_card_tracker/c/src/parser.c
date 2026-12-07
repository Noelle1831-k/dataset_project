#include "app.h"

#include <ctype.h>

static const char *COND_NAMES[6] = {
    "POOR", "PLAYED", "GOOD", "EXCELLENT", "NEAR_MINT", "MINT"
};
static const int COND_SCORES[6] = {10, 25, 40, 60, 80, 100};

int split_words(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
            length += 1;
        }
        if (count >= max_tokens) {
            return max_tokens + 1;
        }
        if (length >= MAX_TOKEN) {
            length = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], start, (size_t)length);
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_identifier(const char *token, int low, int high, char *out, int out_size) {
    int length = (int)strlen(token);
    if (length < low || length > high || length >= out_size) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 'a' + 'A');
        } else if ((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_') {
            out[index] = ch;
        } else {
            return 0;
        }
    }
    out[length] = '\0';
    return 1;
}

int parse_integer(const char *token, int low, int high, int *out) {
    int length = (int)strlen(token);
    if (length < 1 || length > 4) {
        return 0;
    }
    int value = 0;
    for (int index = 0; index < length; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int condition_score(const char *cond) {
    for (int index = 0; index < 6; index += 1) {
        if (strcmp(COND_NAMES[index], cond) == 0) {
            return COND_SCORES[index];
        }
    }
    return -1;
}

const char *condition_name(int index) {
    if (index < 0 || index >= 6) {
        return "";
    }
    return COND_NAMES[index];
}

int parse_condition(const char *token, char *out, int out_size) {
    char cond[COND_LEN];
    if (!parse_identifier(token, 1, 10, cond, COND_LEN)) {
        return 0;
    }
    if (condition_score(cond) < 0) {
        return 0;
    }
    copy_string(out, (size_t)out_size, cond);
    return 1;
}

int parse_tags(const char *arg, char tags[][TAG_LEN], int *tag_count, const char **error) {
    if (strcmp(arg, "-") == 0) {
        *tag_count = 0;
        return 1;
    }
    if (strlen(arg) >= 64) {
        *error = "ARG";
        return 0;
    }
    char work[64];
    copy_string(work, sizeof(work), arg);
    char *cursor = work;
    int count = 0;
    while (1) {
        char *comma = strchr(cursor, ',');
        if (comma != NULL) {
            *comma = '\0';
        }
        if (count >= MAX_TAGS) {
            *error = "LIMIT";
            return 0;
        }
        if (!parse_identifier(cursor, 1, 10, tags[count], TAG_LEN)) {
            *error = "ARG";
            return 0;
        }
        for (int index = 0; index < count; index += 1) {
            if (strcmp(tags[index], tags[count]) == 0) {
                *error = "DUPLICATE";
                return 0;
            }
        }
        count += 1;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    for (int index = 1; index < count; index += 1) {
        char held[TAG_LEN];
        copy_string(held, TAG_LEN, tags[index]);
        int pos = index;
        while (pos > 0 && strcmp(tags[pos - 1], held) > 0) {
            copy_string(tags[pos], TAG_LEN, tags[pos - 1]);
            pos -= 1;
        }
        copy_string(tags[pos], TAG_LEN, held);
    }
    *tag_count = count;
    return 1;
}

int parse_search_args(char tokens[][MAX_TOKEN], int token_count,
                      SearchFilter *filter, const char **error) {
    if (token_count != 5) {
        *error = "SYNTAX";
        return 0;
    }
    memset(filter, 0, sizeof(*filter));
    filter->any_folder = 1;
    filter->any_tag = 1;
    filter->any_condition = 1;
    if (strcmp(tokens[1], "*") != 0) {
        if (!parse_identifier(tokens[1], 1, 12, filter->folder, FOLDER_LEN)) {
            *error = "ARG";
            return 0;
        }
        filter->any_folder = 0;
    }
    if (strcmp(tokens[2], "*") != 0) {
        if (!parse_identifier(tokens[2], 1, 10, filter->tag, TAG_LEN)) {
            *error = "ARG";
            return 0;
        }
        filter->any_tag = 0;
    }
    if (strcmp(tokens[3], "*") != 0) {
        if (!parse_condition(tokens[3], filter->minimum, COND_LEN)) {
            *error = "DOMAIN";
            return 0;
        }
        filter->any_condition = 0;
    }
    if (!parse_integer(tokens[4], 0, 99, &filter->min_qty)) {
        *error = "ARG";
        return 0;
    }
    return 1;
}

int parse_rank_args(char tokens[][MAX_TOKEN], int token_count,
                    int *count, char *key, const char **error) {
    if (token_count != 3) {
        *error = "SYNTAX";
        return 0;
    }
    if (!parse_integer(tokens[1], 1, 64, count)) {
        *error = "ARG";
        return 0;
    }
    if (!parse_identifier(tokens[2], 1, 6, key, FIELD_LEN)) {
        *error = "DOMAIN";
        return 0;
    }
    if (strcmp(key, "VALUE") != 0 && strcmp(key, "QTY") != 0 &&
        strcmp(key, "COND") != 0 && strcmp(key, "NAME") != 0) {
        *error = "DOMAIN";
        return 0;
    }
    return 1;
}

int parse_update_args(char tokens[][MAX_TOKEN], int token_count, int *id,
                      char *field, char *value, const char **error) {
    if (token_count != 4) {
        *error = "SYNTAX";
        return 0;
    }
    if (!parse_integer(tokens[1], 1, 9999, id)) {
        *error = "ARG";
        return 0;
    }
    if (!parse_identifier(tokens[2], 1, 8, field, FIELD_LEN)) {
        *error = "DOMAIN";
        return 0;
    }
    if (strcmp(field, "QTY") != 0 && strcmp(field, "COND") != 0 &&
        strcmp(field, "FOLDER") != 0 && strcmp(field, "NAME") != 0 &&
        strcmp(field, "TAG") != 0) {
        *error = "DOMAIN";
        return 0;
    }
    if (strcmp(field, "QTY") == 0) {
        int qty = 0;
        if (!parse_integer(tokens[3], 0, 99, &qty)) {
            *error = "ARG";
            return 0;
        }
        snprintf(value, VALUE_LEN, "%d", qty);
    } else if (strcmp(field, "COND") == 0) {
        if (!parse_condition(tokens[3], value, VALUE_LEN)) {
            *error = "DOMAIN";
            return 0;
        }
    } else if (strcmp(field, "FOLDER") == 0) {
        if (!parse_identifier(tokens[3], 1, 12, value, VALUE_LEN)) {
            *error = "ARG";
            return 0;
        }
    } else if (strcmp(field, "NAME") == 0) {
        if (!parse_identifier(tokens[3], 1, 18, value, VALUE_LEN)) {
            *error = "ARG";
            return 0;
        }
    } else {
        if (strlen(tokens[3]) < 2 || (tokens[3][0] != '+' && tokens[3][0] != '-')) {
            *error = "ARG";
            return 0;
        }
        char tag[TAG_LEN];
        if (!parse_identifier(tokens[3] + 1, 1, 10, tag, TAG_LEN)) {
            *error = "ARG";
            return 0;
        }
        snprintf(value, VALUE_LEN, "%c%s", tokens[3][0], tag);
    }
    return 1;
}
