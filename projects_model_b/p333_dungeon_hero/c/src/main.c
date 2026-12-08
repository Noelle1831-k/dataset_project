#include "common.h"

typedef struct {
    Registry registry;
    Journal journal;
} Dungeon;

static const char *const COMMANDS[] = {"REGISTER", "ACT", "ROLLBACK", "FILTER",
                                       "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
enum { CMD_REGISTER, CMD_ACT, CMD_ROLLBACK, CMD_FILTER,
       CMD_LEADERBOARD, CMD_REPORT, CMD_EXIT, CMD_QUIT };

static void append_text(char *out, size_t cap, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used > 0 && *used < cap - 1) {
        out[*used] = '\n';
        *used += 1;
    }
    if (*used + length >= cap) {
        length = cap - 1 - *used;
    }
    memcpy(out + *used, text, length);
    *used += length;
    out[*used] = '\0';
}

static int is_blank_line(const char *line) {
    for (size_t i = 0; line[i] != '\0'; i += 1) {
        if (!isspace((unsigned char)line[i])) {
            return 0;
        }
    }
    return 1;
}

static void do_register(Dungeon *state, const TokenList *tokens, char *out, size_t cap) {
    const char *allowed[] = {"hero", "class", "hp", "atk", "def", "gold", "floor"};
    PairMap pairs;
    if (!lex_unpack(tokens, 1, allowed, 7, allowed, 7, &pairs)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    const char *id = lex_get(&pairs, "hero");
    if (!dom_valid_id(id)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    ops_register(&state->registry, &state->journal, &pairs, id, out, cap);
}

static void do_act(Dungeon *state, const TokenList *tokens, char *out, size_t cap) {
    const char *allowed[] = {"hero", "action", "power"};
    PairMap pairs;
    if (!lex_unpack(tokens, 1, allowed, 3, allowed, 3, &pairs)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    const char *id = lex_get(&pairs, "hero");
    if (!dom_valid_id(id)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    ops_act(&state->registry, &state->journal, &pairs, id, out, cap);
}

static void do_rollback(Dungeon *state, const TokenList *tokens, char *out, size_t cap) {
    const char *allowed[] = {"hero", "steps"};
    PairMap pairs;
    if (!lex_unpack(tokens, 1, allowed, 2, allowed, 2, &pairs)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    const char *id = lex_get(&pairs, "hero");
    if (!dom_valid_id(id)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    int64_t steps = 0;
    int steps_ok = lex_to_int(lex_get(&pairs, "steps"), 1, 64, &steps);
    ops_rollback(&state->registry, &state->journal, id, steps_ok, steps, out, cap);
}

static void do_filter(Dungeon *state, const TokenList *tokens, char *out, size_t cap) {
    const char *allowed[] = {"class", "status", "min_score", "max_hp"};
    PairMap pairs;
    if (!lex_unpack(tokens, 1, allowed, 4, NULL, 0, &pairs)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (pairs.count == 0) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    char cls[10];
    const char *class_filter = NULL;
    if (lex_get(&pairs, "class") != NULL) {
        lex_normalized(lex_get(&pairs, "class"), cls, sizeof(cls));
        int class_ok = 0;
        for (int i = 0; i < DOM_CLASS_COUNT; i += 1) {
            if (strcmp(cls, DOM_CLASSES[i]) == 0) {
                class_ok = 1;
            }
        }
        if (!class_ok) {
            snprintf(out, cap, "ERR CLASS");
            return;
        }
        class_filter = cls;
    }
    int use_status = 0;
    LifeStatus status = LIFE_ACTIVE;
    if (lex_get(&pairs, "status") != NULL) {
        char text[10];
        lex_normalized(lex_get(&pairs, "status"), text, sizeof(text));
        use_status = dom_parse_status(text, &status) == ST_OK;
        if (!use_status) {
            snprintf(out, cap, "ERR STATUS");
            return;
        }
    }
    int use_min = 0;
    int64_t min_score = 0;
    if (lex_get(&pairs, "min_score") != NULL) {
        if (!lex_to_int(lex_get(&pairs, "min_score"), 0, 1000000000, &min_score)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        use_min = 1;
    }
    int use_max = 0;
    int64_t max_hp = 0;
    if (lex_get(&pairs, "max_hp") != NULL) {
        if (!lex_to_int(lex_get(&pairs, "max_hp"), 0, 9999, &max_hp)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        use_max = 1;
    }
    Hero ordered[MAX_HEROES];
    Hero selected[MAX_HEROES];
    size_t ordered_count = 0;
    size_t selected_count = 0;
    reg_ordered(&state->registry, ordered, &ordered_count);
    selected_count = srch_matching(ordered, ordered_count, class_filter, use_status,
                                   status, use_min, min_score, use_max, max_hp, selected);
    size_t used = 0;
    char line[128];
    snprintf(line, sizeof(line), "FILTER count=%zu", selected_count);
    append_text(out, cap, &used, line);
    if (selected_count == 0) {
        append_text(out, cap, &used, "EMPTY");
    } else {
        for (size_t i = 0; i < selected_count; i += 1) {
            met_hero(&selected[i], line, sizeof(line));
            append_text(out, cap, &used, line);
        }
    }
}

static void do_leaderboard(Dungeon *state, const TokenList *tokens, char *out, size_t cap) {
    const char *allowed[] = {"top", "sort"};
    const char *required[] = {"top"};
    PairMap pairs;
    if (!lex_unpack(tokens, 1, allowed, 2, required, 1, &pairs)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int64_t top = 0;
    if (!lex_to_int(lex_get(&pairs, "top"), 1, 100, &top)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    char field[10] = "score";
    if (lex_get(&pairs, "sort") != NULL) {
        lex_normalized(lex_get(&pairs, "sort"), field, sizeof(field));
    }
    int field_ok = 0;
    for (int i = 0; i < DOM_SORT_COUNT; i += 1) {
        if (strcmp(field, DOM_SORTS[i]) == 0) {
            field_ok = 1;
        }
    }
    if (!field_ok) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Hero ordered[MAX_HEROES];
    Hero ranked[MAX_HEROES];
    size_t ordered_count = 0;
    reg_ordered(&state->registry, ordered, &ordered_count);
    size_t ranked_count = srch_leaderboard(ordered, ordered_count, top, field, ranked);
    size_t used = 0;
    char line[128];
    snprintf(line, sizeof(line), "LEADERBOARD n=%zu sort=%s", ranked_count, field);
    append_text(out, cap, &used, line);
    if (ranked_count == 0) {
        append_text(out, cap, &used, "EMPTY");
    } else {
        for (size_t i = 0; i < ranked_count; i += 1) {
            met_rank((int64_t)(i + 1), &ranked[i], line, sizeof(line));
            append_text(out, cap, &used, line);
        }
    }
}

static void do_report(Dungeon *state, const TokenList *tokens, char *out, size_t cap) {
    const char *allowed[] = {"hero"};
    PairMap pairs;
    if (!lex_unpack(tokens, 1, allowed, 1, allowed, 1, &pairs)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    Hero *hero = NULL;
    if (reg_find(&state->registry, lex_get(&pairs, "hero"), &hero) != ST_OK) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    Hero ordered[MAX_HEROES];
    size_t count = 0;
    reg_ordered(&state->registry, ordered, &count);
    Stats stats;
    met_calculate(ordered, count, &stats);
    char report[512];
    char stats_line[512];
    met_report(hero, report, sizeof(report));
    met_stats(&stats, stats_line, sizeof(stats_line));
    size_t used = 0;
    append_text(out, cap, &used, report);
    append_text(out, cap, &used, stats_line);
}

static int cli_handle(Dungeon *state, const char *line, char *out, size_t cap) {
    out[0] = '\0';
    if (is_blank_line(line)) {
        return 0;
    }
    TokenList tokens;
    if (!lex_tokenize(line, &tokens)) {
        snprintf(out, cap, "ERR SYNTAX");
        return 0;
    }
    int command = lex_command(&tokens, COMMANDS, 8);
    if (command < 0) {
        snprintf(out, cap, "ERR CMD");
        return 0;
    }
    if (command == CMD_EXIT || command == CMD_QUIT) {
        if (tokens.count != 1) {
            snprintf(out, cap, "ERR SYNTAX");
            return 0;
        }
        snprintf(out, cap, "BYE");
        return 1;
    }
    if (command == CMD_REGISTER) {
        do_register(state, &tokens, out, cap);
    } else if (command == CMD_ACT) {
        do_act(state, &tokens, out, cap);
    } else if (command == CMD_ROLLBACK) {
        do_rollback(state, &tokens, out, cap);
    } else if (command == CMD_FILTER) {
        do_filter(state, &tokens, out, cap);
    } else if (command == CMD_LEADERBOARD) {
        do_leaderboard(state, &tokens, out, cap);
    } else {
        do_report(state, &tokens, out, cap);
    }
    return 0;
}

int main(void) {
    Dungeon state;
    memset(&state, 0, sizeof(state));
    char line[600];
    char output[12000];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int stop = cli_handle(&state, line, output, sizeof(output));
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&state.journal);
    return 0;
}
