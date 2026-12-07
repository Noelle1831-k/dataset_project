#include "common.h"

static const char *INIT_KEYS[] = {"home", "away", "mode"};
static const char *STEP_KEYS[] = {"n"};
static const char *FLAG_KEYS[] = {"team", "kind"};
static const char *QUERY_KEYS[] = {"filter", "value"};
static const char *MODE_CHOICES[] = {"LENIENT", "STANDARD", "STRICT"};
static const char *KIND_CHOICES[] = {"FOUL", "OFFSIDE", "CARD", "TIME", "GOAL"};
static const char *FILTER_CHOICES[] = {"KIND", "TEAM", "MODE"};

static void copy_lower(char *dst, size_t cap, const char *src) {
    size_t i;
    for (i = 0; i < cap - 1 && src[i] != '\0'; i++) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[i] = '\0';
}

static void copy_upper(char *dst, size_t cap, const char *src) {
    size_t i;
    for (i = 0; i < cap - 1 && src[i] != '\0'; i++) {
        dst[i] = (char)toupper((unsigned char)src[i]);
    }
    dst[i] = '\0';
}

static bool handle_query(OpsEngine *ops, const LexLine *line, const char **code) {
    LexFields fields;
    char filter[MODE_CAP];
    char field[MODE_CAP];
    char probe[LEX_VALUE_CAP];
    const char *value;
    int64_t hits;
    if (!lex_pairs(line, QUERY_KEYS, 2, &fields, code)) {
        return false;
    }
    if (!lex_choice(&fields, "filter", FILTER_CHOICES, 3, filter, sizeof(filter), code)) {
        return false;
    }
    value = lex_find(&fields, "value");
    if (value == NULL) {
        *code = "ARG";
        return false;
    }
    if (!ops->hasMatch) {
        *code = "STATE";
        return false;
    }
    copy_lower(field, sizeof(field), filter);
    if (strcmp(field, "team") == 0) {
        copy_lower(probe, sizeof(probe), value);
    } else {
        copy_upper(probe, sizeof(probe), value);
    }
    if (!srch_matches(field, probe, ops->registry)) {
        *code = "ARG";
        return false;
    }
    hits = srch_count(ops->journal, field, probe);
    met_render_query(hits, field, probe);
    return true;
}

static bool dispatch(OpsEngine *ops, const LexLine *line, bool *stop, const char **code) {
    LexFields fields;
    *stop = false;
    if (strcmp(line->word, "EXIT") == 0 || strcmp(line->word, "QUIT") == 0) {
        *stop = true;
        return true;
    }
    if (strcmp(line->word, "INIT") == 0) {
        char home[NAME_CAP];
        char away[NAME_CAP];
        char mode[MODE_CAP];
        if (!lex_pairs(line, INIT_KEYS, 3, &fields, code)) {
            return false;
        }
        if (!lex_team(&fields, "home", home, sizeof(home), code)) {
            return false;
        }
        if (!lex_team(&fields, "away", away, sizeof(away), code)) {
            return false;
        }
        if (!lex_choice(&fields, "mode", MODE_CHOICES, 3, mode, sizeof(mode), code)) {
            return false;
        }
        return ops_init_match(ops, home, away, mode, code);
    }
    if (strcmp(line->word, "STEP") == 0) {
        int64_t count = 0;
        if (!lex_pairs(line, STEP_KEYS, 1, &fields, code)) {
            return false;
        }
        if (!lex_int(&fields, "n", 1, 50, &count, code)) {
            return false;
        }
        return ops_step(ops, count, code);
    }
    if (strcmp(line->word, "FLAG") == 0) {
        char ident[NAME_CAP];
        char kind[MODE_CAP];
        if (!lex_pairs(line, FLAG_KEYS, 2, &fields, code)) {
            return false;
        }
        if (!lex_team(&fields, "team", ident, sizeof(ident), code)) {
            return false;
        }
        if (!lex_choice(&fields, "kind", KIND_CHOICES, 5, kind, sizeof(kind), code)) {
            return false;
        }
        return ops_flag(ops, ident, kind, code);
    }
    if (strcmp(line->word, "UNDO") == 0) {
        return ops_undo(ops, code);
    }
    if (strcmp(line->word, "STATE") == 0) {
        return ops_state(ops, code);
    }
    if (strcmp(line->word, "STATS") == 0) {
        if (!ops->hasMatch) {
            *code = "STATE";
            return false;
        }
        met_render_stats(ops->registry, &ops->match, ops->journal);
        return true;
    }
    if (strcmp(line->word, "QUERY") == 0) {
        return handle_query(ops, line, code);
    }
    *code = "SYNTAX";
    return false;
}

int main(void) {
    static JrLog journal;
    static OpsEngine ops;
    RegIndex reg;
    LexLine line;
    char buffer[4096];
    jrn_init(&journal);
    reg_reset(&reg);
    ops_init(&ops, &reg, &journal);
    while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
        bool stop = false;
        const char *code = NULL;
        if (!lex_split(buffer, &line)) {
            continue;
        }
        if (!dispatch(&ops, &line, &stop, &code)) {
            printf("ERR %s\n", code);
            continue;
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
