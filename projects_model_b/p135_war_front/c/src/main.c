#include "common.h"

static const char *dispatch(Registry *reg, Journal *journal,
                            const char *command, const char *const *args,
                            int nargs, char *out, size_t cap) {
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, journal, args, nargs, out, cap);
    }
    if (strcmp(command, "MOBILIZE") == 0) {
        return ops_mobilize(reg, journal, args, nargs, out, cap);
    }
    if (strcmp(command, "ENGAGE") == 0) {
        return ops_engage(reg, journal, args, nargs, out, cap);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (nargs != 0) {
            return "SYNTAX";
        }
        if (!jrn_rollback(journal, reg)) {
            return "EMPTY_JOURNAL";
        }
        snprintf(out, cap, "OK ROLLBACK %d", jrn_depth(journal));
        return NULL;
    }
    return "UNKNOWN_COMMAND";
}

static const char *run_line(Registry *reg, Journal *journal, TokenList *list,
                            Unit *rows, char *out, size_t cap) {
    if (list->count == 0) {
        return NULL;
    }
    char command[16];
    snprintf(command, sizeof command, "%s", list->items[0]);
    for (size_t i = 0; command[i] != '\0'; i++) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return "EXIT_NOW";
    }
    int nargs = list->count - 1;
    const char *args[WF_MAX_TOKENS];
    for (int i = 0; i < nargs; i++) {
        args[i] = list->items[i + 1];
    }
    out[0] = '\0';
    if (strcmp(command, "FILTER") == 0) {
        Criteria crit;
        const char *err = srch_criteria(list, 1, &crit);
        if (err != NULL) {
            return err;
        }
        int count = srch_filter(reg, &crit, rows, WF_MAX_UNITS);
        if (count == 0) {
            printf("NONE\n");
        }
        for (int i = 0; i < count; i++) {
            met_render_unit(&rows[i], out, cap);
            printf("%s\n", out);
        }
        out[0] = '\0';
        return NULL;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (nargs != 1) {
            return "SYNTAX";
        }
        const char *err = NULL;
        int64_t k = 0;
        if (!lex_uint(args[0], 1, 100, &k, &err)) {
            return err;
        }
        int count = srch_top(reg, k, rows, WF_MAX_UNITS);
        if (count == 0) {
            printf("NONE\n");
        }
        for (int i = 0; i < count; i++) {
            met_render_rank(i + 1, &rows[i], out, cap);
            printf("%s\n", out);
        }
        out[0] = '\0';
        return NULL;
    }
    if (strcmp(command, "STATS") == 0) {
        if (nargs != 0) {
            return "SYNTAX";
        }
        Stats stats;
        met_compute(reg, &stats);
        met_render_stats(&stats, out, cap);
        return NULL;
    }
    return dispatch(reg, journal, command, args, nargs, out, cap);
}

int main(void) {
    Registry reg;
    Journal journal;
    reg_init(&reg);
    jrn_init(&journal);
    Unit *rows = (Unit *)malloc((size_t)WF_MAX_UNITS * sizeof(Unit));
    if (rows == NULL) {
        return 1;
    }
    char line[2048];
    char out[256];
    while (fgets(line, sizeof line, stdin) != NULL) {
        TokenList list;
        if (lex_tokenize(line, &list) != 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        out[0] = '\0';
        const char *err = run_line(&reg, &journal, &list, rows, out, sizeof out);
        if (err != NULL && strcmp(err, "EXIT_NOW") == 0) {
            break;
        }
        if (err != NULL) {
            printf("ERR %s\n", err);
        } else if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    free(rows);
    reg_free(&reg);
    jrn_free(&journal);
    return 0;
}
