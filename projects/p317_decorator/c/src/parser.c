#include "app.h"

#include <ctype.h>

int tokenize(char *line, char **fields, int maximum) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < maximum) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        fields[count] = cursor;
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

bool is_ident(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 20) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool is_color(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (text[i] < 'a' || text[i] > 'z') {
            return false;
        }
    }
    return true;
}

bool is_kind(const char *text) {
    return strcmp(text, "border") == 0 || strcmp(text, "frame") == 0 ||
           strcmp(text, "ornament") == 0 || strcmp(text, "pattern") == 0;
}

bool parse_int_bounded(const char *text, int low, int high, int *value) {
    size_t length = strlen(text);
    if (length < 1) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[0] == '-' || text[0] == '+') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (pos >= length) {
        return false;
    }
    long long number = 0;
    while (pos < length) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000000LL) {
            return false;
        }
        pos += 1;
    }
    number *= sign;
    if (number < low || number > high) {
        return false;
    }
    *value = (int)number;
    return true;
}

static bool fail(Command *out, char *error, const char *code) {
    out->name[0] = '\0';
    snprintf(error, 8, "%s", code);
    return false;
}

static void put_word(Command *out, int *index, const char *text) {
    snprintf(out->words[*index], WORD_BUFFER, "%s", text);
    *index += 1;
}

static bool parse_query(char **fields, int count, Command *out, char *error) {
    if (count < 2) {
        return fail(out, error, "ARGS");
    }
    const char *sub = fields[1];
    out->name[0] = '\0';
    snprintf(out->name, 8, "QUERY");
    out->word_count = 0;
    out->num_count = 0;
    if (strcmp(sub, "list") == 0 && count == 2) {
        put_word(out, &out->word_count, "list");
        return true;
    }
    if (strcmp(sub, "stats") == 0 && count == 2) {
        put_word(out, &out->word_count, "stats");
        return true;
    }
    if (strcmp(sub, "find") == 0 && count == 3 && is_ident(fields[2])) {
        put_word(out, &out->word_count, "find");
        put_word(out, &out->word_count, fields[2]);
        return true;
    }
    if (strcmp(sub, "filter") == 0 && count == 4) {
        const char *field = fields[2];
        if (strcmp(field, "kind") != 0 && strcmp(field, "color") != 0 && strcmp(field, "asset") != 0) {
            return fail(out, error, "FIELD");
        }
        put_word(out, &out->word_count, "filter");
        put_word(out, &out->word_count, field);
        put_word(out, &out->word_count, fields[3]);
        return true;
    }
    if (strcmp(sub, "box") == 0 && count == 6) {
        int nums[4];
        for (int i = 0; i < 4; ++i) {
            if (!parse_int_bounded(fields[i + 2], 0, 1000000, &nums[i])) {
                return fail(out, error, "RANGE");
            }
        }
        if (nums[0] > nums[2] || nums[1] > nums[3]) {
            return fail(out, error, "RANGE");
        }
        put_word(out, &out->word_count, "box");
        for (int i = 0; i < 4; ++i) {
            out->nums[i] = nums[i];
        }
        out->num_count = 4;
        return true;
    }
    if (strcmp(sub, "top") == 0 && (count == 3 || count == 4)) {
        int amount = 0;
        if (!parse_int_bounded(fields[2], 1, 1000000, &amount)) {
            return fail(out, error, "RANGE");
        }
        put_word(out, &out->word_count, "top");
        if (count == 4) {
            if (!is_kind(fields[3])) {
                return fail(out, error, "KIND");
            }
            put_word(out, &out->word_count, fields[3]);
        } else {
            put_word(out, &out->word_count, "");
        }
        out->nums[0] = amount;
        out->num_count = 1;
        return true;
    }
    if (strcmp(sub, "hist") == 0 && count == 3 &&
        (strcmp(fields[2], "kind") == 0 || strcmp(fields[2], "color") == 0)) {
        put_word(out, &out->word_count, "hist");
        put_word(out, &out->word_count, fields[2]);
        return true;
    }
    return fail(out, error, "ARGS");
}

bool parse_mutation(char **fields, int count, Command *out, char *error) {
    if (count < 1) {
        return fail(out, error, "ARGS");
    }
    snprintf(out->name, 8, "%s", fields[0]);
    out->word_count = 0;
    out->num_count = 0;
    if (strcmp(fields[0], "DEF") == 0) {
        if (count != 6) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1]) || !is_color(fields[5])) {
            return fail(out, error, "FORMAT");
        }
        if (!is_kind(fields[2])) {
            return fail(out, error, "KIND");
        }
        int width = 0;
        int height = 0;
        if (!parse_int_bounded(fields[3], 1, 1000, &width) ||
            !parse_int_bounded(fields[4], 1, 1000, &height)) {
            return fail(out, error, "RANGE");
        }
        put_word(out, &out->word_count, fields[1]);
        put_word(out, &out->word_count, fields[2]);
        put_word(out, &out->word_count, fields[5]);
        out->nums[0] = width;
        out->nums[1] = height;
        out->num_count = 2;
        return true;
    }
    if (strcmp(fields[0], "ADD") == 0) {
        if (count != 6) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1]) || !is_ident(fields[2])) {
            return fail(out, error, "FORMAT");
        }
        int x = 0;
        int y = 0;
        int scale = 0;
        if (!parse_int_bounded(fields[3], 0, 1000000, &x) ||
            !parse_int_bounded(fields[4], 0, 1000000, &y) ||
            !parse_int_bounded(fields[5], 1, 10, &scale)) {
            return fail(out, error, "RANGE");
        }
        put_word(out, &out->word_count, fields[1]);
        put_word(out, &out->word_count, fields[2]);
        out->nums[0] = x;
        out->nums[1] = y;
        out->nums[2] = scale;
        out->num_count = 3;
        return true;
    }
    if (strcmp(fields[0], "MOVE") == 0) {
        if (count != 4) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1])) {
            return fail(out, error, "FORMAT");
        }
        int x = 0;
        int y = 0;
        if (!parse_int_bounded(fields[2], 0, 1000000, &x) ||
            !parse_int_bounded(fields[3], 0, 1000000, &y)) {
            return fail(out, error, "RANGE");
        }
        put_word(out, &out->word_count, fields[1]);
        out->nums[0] = x;
        out->nums[1] = y;
        out->num_count = 2;
        return true;
    }
    if (strcmp(fields[0], "SCALE") == 0) {
        if (count != 3) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1])) {
            return fail(out, error, "FORMAT");
        }
        int scale = 0;
        if (!parse_int_bounded(fields[2], 1, 10, &scale)) {
            return fail(out, error, "RANGE");
        }
        put_word(out, &out->word_count, fields[1]);
        out->nums[0] = scale;
        out->num_count = 1;
        return true;
    }
    if (strcmp(fields[0], "DEL") == 0) {
        if (count != 2) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1])) {
            return fail(out, error, "FORMAT");
        }
        put_word(out, &out->word_count, fields[1]);
        return true;
    }
    if (strcmp(fields[0], "UNDO") == 0) {
        if (count != 2) {
            return fail(out, error, "ARGS");
        }
        int amount = 0;
        if (!parse_int_bounded(fields[1], 1, 1000000, &amount)) {
            return fail(out, error, "RANGE");
        }
        out->nums[0] = amount;
        out->num_count = 1;
        return true;
    }
    if (strcmp(fields[0], "QUERY") == 0) {
        return parse_query(fields, count, out, error);
    }
    return fail(out, error, "CMD");
}
