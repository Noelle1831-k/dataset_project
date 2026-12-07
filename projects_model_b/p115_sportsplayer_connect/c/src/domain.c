#include "common.h"

static void copy_text(char dest[16], const char *source) {
    snprintf(dest, 16, "%s", source);
}

static void set_error(char error[16], const char *code) {
    snprintf(error, 16, "%s", code);
}

int dom_decode(char **tokens, int count, Athlete *athlete, char error[16]) {
    if (count != 5) {
        set_error(error, "SYNTAX");
        return ST_BAD_SYNTAX;
    }
    int64_t aid = 0;
    int64_t skill = 0;
    int64_t avail = 0;
    if (!lex_int(tokens[0], 1, 9999, &aid) ||
        !lex_int(tokens[3], 1, 10, &skill) ||
        !lex_int(tokens[4], 1, 40, &avail)) {
        set_error(error, "ARG");
        return ST_BAD_ARG;
    }
    if (!lex_name(tokens[1]) || !lex_sport(tokens[2])) {
        set_error(error, "ARG");
        return ST_BAD_ARG;
    }
    memset(athlete, 0, sizeof(Athlete));
    athlete->id = aid;
    snprintf(athlete->name, sizeof(athlete->name), "%s", tokens[1]);
    snprintf(athlete->sport, sizeof(athlete->sport), "%s", tokens[2]);
    athlete->skill = skill;
    athlete->avail = avail;
    athlete->matches = 0;
    return ST_OK;
}

int dom_apply(Athlete *athlete, const char *field, const char *raw, char error[16]) {
    int64_t value = 0;
    if (strcmp(field, "name") == 0) {
        if (!lex_name(raw)) {
            set_error(error, "ARG");
            return ST_BAD_ARG;
        }
        snprintf(athlete->name, sizeof(athlete->name), "%s", raw);
        return ST_OK;
    }
    if (strcmp(field, "sport") == 0) {
        if (!lex_sport(raw)) {
            set_error(error, "ARG");
            return ST_BAD_ARG;
        }
        copy_text(athlete->sport, raw);
        return ST_OK;
    }
    if (strcmp(field, "skill") == 0) {
        if (!lex_int(raw, 1, 10, &value)) {
            set_error(error, "ARG");
            return ST_BAD_ARG;
        }
        athlete->skill = value;
        return ST_OK;
    }
    if (strcmp(field, "avail") == 0) {
        if (!lex_int(raw, 1, 40, &value)) {
            set_error(error, "ARG");
            return ST_BAD_ARG;
        }
        athlete->avail = value;
        return ST_OK;
    }
    set_error(error, "FIELD");
    return ST_BAD_ARG;
}

bool dom_can_match(const Athlete *left, const Athlete *right) {
    if (left == NULL || right == NULL) {
        return false;
    }
    return left->id != right->id && strcmp(left->sport, right->sport) == 0;
}
