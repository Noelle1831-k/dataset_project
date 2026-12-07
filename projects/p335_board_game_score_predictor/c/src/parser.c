#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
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
        return 0;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 2000000000LL) {
            return 0;
        }
        index += 1;
    }
    value *= sign;
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_id(const char *text, int *out) {
    return parse_int(text, 1, 1000000, out);
}

int parse_name(const char *text, char *out, size_t size) {
    size_t length = strlen(text);
    if (length < 1 || length > 24 || size <= length) {
        return 0;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return 0;
        }
    }
    memcpy(out, text, length + 1);
    return 1;
}

int trunc_div(int num, int den) {
    if (den <= 0) {
        return 0;
    }
    long long value = (long long)num;
    int sign = 1;
    if (value < 0) {
        sign = -1;
        value = -value;
    }
    return sign * (int)(value / (long long)den);
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    }
    return value;
}

int game_base(const char *gtype) {
    if (strcmp(gtype, "ARENA") == 0) {
        return 500;
    } else if (strcmp(gtype, "RACE") == 0) {
        return 450;
    } else if (strcmp(gtype, "PUZZLE") == 0) {
        return 400;
    } else if (strcmp(gtype, "COOP") == 0) {
        return 350;
    }
    return 0;
}

int strategy_bonus(int strategy) {
    if (strategy == 0) {
        return 40;
    } else if (strategy == 1) {
        return 20;
    } else if (strategy == 2) {
        return 10;
    } else if (strategy == 3) {
        return 30;
    }
    return 0;
}

int strategy_code(const char *text) {
    if (strcmp(text, "AGGR") == 0) {
        return 0;
    } else if (strcmp(text, "BALA") == 0) {
        return 1;
    } else if (strcmp(text, "DEFE") == 0) {
        return 2;
    } else if (strcmp(text, "ADPT") == 0) {
        return 3;
    }
    return -1;
}

const char *strategy_name(int strategy) {
    if (strategy == 0) {
        return "AGGR";
    } else if (strategy == 1) {
        return "BALA";
    } else if (strategy == 2) {
        return "DEFE";
    } else if (strategy == 3) {
        return "ADPT";
    }
    return "NONE";
}

int is_game_type(const char *value) {
    if (strcmp(value, "ARENA") != 0 && strcmp(value, "RACE") != 0) {
        if (strcmp(value, "PUZZLE") != 0 && strcmp(value, "COOP") != 0) {
            return 0;
        }
    }
    return 1;
}

int is_strategy(const char *value) {
    return strategy_code(value) >= 0;
}
