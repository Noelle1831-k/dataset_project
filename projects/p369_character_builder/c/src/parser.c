#include "app.h"

const char *RACE_LIST[RACE_COUNT] = {"human", "elf", "dwarf", "orc"};
const char *CLASS_LIST[CLASS_COUNT] = {"warrior", "mage", "rogue", "cleric"};
const char *ATTR_LIST[ATTR_COUNT] = {"str", "dex", "int", "vit", "level"};

int split_line(const char *line, char tokens[MAX_TOKENS][TOKEN_LEN]) {
    int ntokens = 0;
    int pos = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (pos > 0) {
                tokens[ntokens][pos] = '\0';
                ntokens += 1;
                pos = 0;
                if (ntokens >= MAX_TOKENS) {
                    return ntokens;
                }
            }
            i += 1;
            continue;
        }
        if (pos < TOKEN_LEN - 1) {
            tokens[ntokens][pos] = ch;
            pos += 1;
        }
        i += 1;
    }
    if (pos > 0 && ntokens < MAX_TOKENS) {
        tokens[ntokens][pos] = '\0';
        ntokens += 1;
    }
    return ntokens;
}

int is_int_tok(const char *tok) {
    int len = (int)strlen(tok);
    int start = 0;
    int i = 0;
    if (len == 0) {
        return 0;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        start = 1;
        if (len == 1) {
            return 0;
        }
    }
    for (i = start; i < len; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    return 1;
}

long long to_int_tok(const char *tok) {
    long long sign = 1;
    long long acc = 0;
    int start = 0;
    int len = (int)strlen(tok);
    int i = 0;
    if (!is_int_tok(tok)) {
        return 0;
    }
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    for (i = start; i < len; i += 1) {
        acc = acc * 10 + (long long)(tok[i] - '0');
        if (acc > 1000000000000000LL) {
            acc = 1000000000000000LL;
        }
    }
    return sign * acc;
}

int is_word_tok(const char *tok, int maxlen) {
    int len = (int)strlen(tok);
    int i = 0;
    if (len == 0 || len > maxlen) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        if (ch == '_') {
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        return 0;
    }
    return 1;
}

int in_range_ll(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int race_index(const char *value) {
    int i = 0;
    for (i = 0; i < RACE_COUNT; i += 1) {
        if (strcmp(value, RACE_LIST[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int class_index(const char *value) {
    int i = 0;
    for (i = 0; i < CLASS_COUNT; i += 1) {
        if (strcmp(value, CLASS_LIST[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int attr_index(const char *value) {
    int i = 0;
    for (i = 0; i < ATTR_COUNT; i += 1) {
        if (strcmp(value, ATTR_LIST[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int *attr_slot(Character *ch, int index) {
    if (index == 0) {
        return &ch->strv;
    }
    if (index == 1) {
        return &ch->dexv;
    }
    if (index == 2) {
        return &ch->intv;
    }
    if (index == 3) {
        return &ch->vitv;
    }
    return &ch->level;
}
