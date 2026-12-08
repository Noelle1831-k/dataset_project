#include "common.h"

static void execute_plan(char tokens[][TOKEN_CAP], int count, Registry *reg,
                         Journal *journal, OutputLines *out)
{
    char id[ID_CAP];
    char sport[WORD_CAP];
    char goal[WORD_CAP];
    i64 weeks = 0;
    i64 weekly = 0;
    if (count != 6 || !lex_parse_id(tokens[1], id) ||
        !lex_parse_choice(tokens[2], DOM_SPORTS, 4, sport) ||
        !lex_parse_choice(tokens[3], DOM_GOALS, 3, goal) ||
        !lex_parse_int(tokens[4], 1, 12, &weeks) ||
        !lex_parse_int(tokens[5], 1, 14, &weekly)) {
        met_add_text(out, "ERR ARG");
        return;
    }
    (void)ops_create(reg, journal, id, sport, goal, (int)weeks, (int)weekly,
                     out);
}

static void execute_log(char tokens[][TOKEN_CAP], int count, Registry *reg,
                        Journal *journal, OutputLines *out)
{
    char id[ID_CAP];
    i64 sets = 0;
    i64 reps = 0;
    i64 load = 0;
    i64 rpe = 0;
    if (count != 6 || !lex_parse_id(tokens[1], id) ||
        !lex_parse_int(tokens[2], 1, 12, &sets) ||
        !lex_parse_int(tokens[3], 1, 100, &reps) ||
        !lex_parse_int(tokens[4], 0, 400, &load) ||
        !lex_parse_int(tokens[5], 1, 10, &rpe)) {
        met_add_text(out, "ERR ARG");
        return;
    }
    (void)ops_log(reg, journal, id, (int)sets, (int)reps, (int)load, (int)rpe,
                  out);
}

static void execute_adjust(char tokens[][TOKEN_CAP], int count, Registry *reg,
                           Journal *journal, OutputLines *out)
{
    char id[ID_CAP];
    char goal[WORD_CAP];
    i64 weekly = 0;
    if (count != 4 || !lex_parse_id(tokens[1], id) ||
        !lex_parse_int(tokens[2], 1, 14, &weekly) ||
        !lex_parse_choice(tokens[3], DOM_GOALS, 3, goal)) {
        met_add_text(out, "ERR ARG");
        return;
    }
    (void)ops_adjust(reg, journal, id, (int)weekly, goal, out);
}

static void execute_report(char tokens[][TOKEN_CAP], int count, Registry *reg,
                           OutputLines *out)
{
    char id[ID_CAP];
    Plan *plan;
    if (count != 2 || !lex_parse_id(tokens[1], id)) {
        met_add_text(out, "ERR ARG");
        return;
    }
    plan = reg_find(reg, id);
    if (plan == NULL) {
        met_add_text(out, "ERR NOT_FOUND");
        return;
    }
    met_report(plan, out);
}

static void execute_rank(char tokens[][TOKEN_CAP], int count, Registry *reg,
                         OutputLines *out)
{
    char sport[WORD_CAP];
    char metric[WORD_CAP];
    i64 limit = 0;
    RankRow rows[MAX_PLANS];
    int found;
    if (count != 4 ||
        !lex_parse_choice(tokens[1], DOM_SPORTS, 4, sport) ||
        !lex_parse_choice(tokens[2], DOM_METRICS, 3, metric) ||
        !lex_parse_int(tokens[3], 1, 10, &limit)) {
        met_add_text(out, "ERR ARG");
        return;
    }
    found = srch_rank(reg, sport, metric, (int)limit, rows, MAX_PLANS);
    met_rank(sport, metric, rows, found, out);
}

static int dispatch(char tokens[][TOKEN_CAP], int count, Registry *reg,
                    Journal *journal, OutputLines *out)
{
    char command[TOKEN_CAP];
    strcpy(command, tokens[0]);
    lex_uppercase(command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            met_add_text(out, "ERR ARG");
        }
        return 1;
    }
    if (strcmp(command, "PLAN") == 0) {
        execute_plan(tokens, count, reg, journal, out);
        return 0;
    }
    if (strcmp(command, "LOG") == 0) {
        execute_log(tokens, count, reg, journal, out);
        return 0;
    }
    if (strcmp(command, "ADJUST") == 0) {
        execute_adjust(tokens, count, reg, journal, out);
        return 0;
    }
    if (strcmp(command, "REPORT") == 0) {
        execute_report(tokens, count, reg, out);
        return 0;
    }
    if (strcmp(command, "RANK") == 0) {
        execute_rank(tokens, count, reg, out);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        char action[WORD_CAP];
        char id[ID_CAP];
        if (count != 1) {
            met_add_text(out, "ERR ARG");
        } else if (!jrn_undo(journal, reg, action, id)) {
            met_add_text(out, "ERR EMPTY");
        } else {
            char text[LINE_CAP];
            snprintf(text, sizeof(text), "OK UNDO action=%s id=%s", action, id);
            met_add_text(out, text);
        }
        return 0;
    }
    met_add_text(out, "ERR SYNTAX");
    return 0;
}

int main(void)
{
    Registry registry;
    Journal journal;
    char line[512];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_CAP];
        OutputLines out;
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        int stop;
        int index;
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        met_clear(&out);
        stop = dispatch(tokens, count, &registry, &journal, &out);
        for (index = 0; index < out.count; ++index) {
            printf("%s\n", out.rows[index]);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
