#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *text, int *output) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    int negative = 0;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos += 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483648LL) {
            return 0;
        }
        pos += 1;
    }
    if (negative) {
        if (value > 2147483648LL) {
            return 0;
        }
        *output = (int)(-value);
    } else {
        if (value > 2147483647LL) {
            return 0;
        }
        *output = (int)value;
    }
    return 1;
}

int parse_nonneg(const char *text, int *output) {
    int value = 0;
    if (!parse_int(text, &value) || value < 0) {
        return 0;
    }
    *output = value;
    return 1;
}

int valid_name(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int terrain_id(const char *text) {
    const char *names[5] = {"plains", "hills", "forest", "coast", "desert"};
    if (strcmp(text, "all") == 0) {
        return 5;
    }
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(text, names[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *terrain_name(int terrain) {
    const char *names[5] = {"plains", "hills", "forest", "coast", "desert"};
    if (terrain >= 0 && terrain < 5) {
        return names[terrain];
    }
    return "all";
}

int score_bonus(int terrain) {
    const int values[5] = {100, 300, 250, 150, 50};
    return terrain >= 0 && terrain < 5 ? values[terrain] : 0;
}

int attack_bonus(int terrain) {
    const int values[5] = {1000, 400, 800, 600, 0};
    return terrain >= 0 && terrain < 5 ? values[terrain] : 0;
}

int defense_bonus(int terrain) {
    const int values[5] = {2000, 4000, 3000, 1000, 0};
    return terrain >= 0 && terrain < 5 ? values[terrain] : 0;
}

int territory_score(int power, int loyalty, int terrain) {
    return power * 3 + loyalty * 2 + score_bonus(terrain);
}

void print_error(const char *code) {
    printf("ERR %s\n", code);
}

void uppercase_text(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}
