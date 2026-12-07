#include "common.h"

static void handle_filter(Registry *reg, char **args, size_t nargs) {
    int64_t low = 0;
    int64_t high = MAX_BPS;
    int64_t value = 0;
    Envelope rows[MAX_ENVELOPES];
    size_t count;
    size_t index;
    if (!dom_is_mode(args[0])) {
        met_err_bad_arg("mode");
        return;
    }
    if (nargs >= 2) {
        if (lex_int(args[1], 0, MAX_BPS, &value) != ST_OK) {
            met_err_bad_arg("min_bps");
            return;
        }
        low = value;
    }
    if (nargs == 3) {
        if (lex_int(args[2], 0, MAX_BPS, &value) != ST_OK) {
            met_err_bad_arg("max_bps");
            return;
        }
        high = value;
    }
    if (low > high) {
        met_err_bad_arg("range");
        return;
    }
    count = srch_filter(reg, args[0], low, high, rows, MAX_ENVELOPES);
    printf("OK FILTER mode=%s min=%" PRId64 " max=%" PRId64 " count=%zu\n",
           args[0], low, high, count);
    for (index = 0; index < count; index += 1) {
        printf("ROW id=%s limit=%" PRId64 " spent=%" PRId64 " util=%" PRId64
               " status=%s\n",
               rows[index].id, rows[index].limit, rows[index].spent,
               dom_util_bps(&rows[index]), dom_status(&rows[index]));
    }
}

static void handle_rollback(Registry *reg, JournalLog *journal, int64_t *alerts,
                            char **args) {
    int64_t steps = 0;
    const Snapshot *snap = NULL;
    if (lex_int(args[0], 1, 1000, &steps) != ST_OK) {
        met_err_bad_arg("steps");
        return;
    }
    if (!jrn_rollback(journal, steps, &snap)) {
        printf("ERR ROLLBACK_RANGE %" PRId64 "\n", steps);
        return;
    }
    dom_restore(reg, snap, alerts);
    printf("OK ROLLBACK steps=%" PRId64 " envelopes=%zu depth=%zu\n", steps,
           reg_count(reg), jrn_depth(journal));
}

static bool dispatch(Registry *reg, JournalLog *journal, int64_t *alerts,
                     char **tokens, size_t ntok) {
    const char *head = tokens[0];
    size_t nargs = ntok - 1;
    char **args = tokens + 1;
    if (!lex_known(head)) {
        met_err_unknown(head);
        return false;
    }
    if (!lex_arity(head, nargs)) {
        met_err_syntax(lex_usage(head));
        return false;
    }
    if (strcmp(head, "REGISTER") == 0) {
        ops_register(reg, journal, alerts, args[0], args[1]);
        return false;
    }
    if (strcmp(head, "SPEND") == 0) {
        ops_spend(reg, journal, alerts, args[0], args[1]);
        return false;
    }
    if (strcmp(head, "ADJUST") == 0) {
        ops_adjust(reg, journal, alerts, args[0], args[1]);
        return false;
    }
    if (strcmp(head, "REMOVE") == 0) {
        ops_remove(reg, journal, alerts, args[0]);
        return false;
    }
    if (strcmp(head, "ROLLBACK") == 0) {
        handle_rollback(reg, journal, alerts, args);
        return false;
    }
    if (strcmp(head, "FILTER") == 0) {
        handle_filter(reg, args, nargs);
        return false;
    }
    if (strcmp(head, "REPORT") == 0) {
        met_report(reg, *alerts);
        return false;
    }
    return true;
}

int main(void) {
    Registry reg;
    JournalLog journal;
    int64_t alerts = 0;
    char line[4096];
    char *tokens[MAX_TOKENS];
    reg_init(&reg);
    if (!jrn_init(&journal, JOURNAL_CAPACITY)) {
        fprintf(stderr, "journal init failed\n");
        return 1;
    }
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        size_t ntok = lex_split(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (dispatch(&reg, &journal, &alerts, tokens, ntok)) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
