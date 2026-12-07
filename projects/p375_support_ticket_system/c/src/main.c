#include "app.h"

static void apply_mutation(Store *store, History *hist, const char *cmd,
                           char **args, int argc, Outcome *out) {
    Ticket snapshot[MAX_TICKETS];
    int count = store_snapshot(store, snapshot);
    if (strcmp(cmd, "CREATE") == 0) {
        create_ticket(store, args, argc, out);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        update_ticket(store, args, argc, out);
    } else if (strcmp(cmd, "ASSIGN") == 0) {
        assign_ticket(store, args, argc, out);
    } else if (strcmp(cmd, "ESCALATE") == 0) {
        escalate_ticket(store, args, argc, out);
    } else {
        purge_tickets(store, args, argc, out);
    }
    if (out->ok) {
        history_record(hist, snapshot, count);
    }
}

static void dispatch(Store *store, History *hist, char **tokens, int count, Outcome *out) {
    char **args = tokens + 1;
    int argc = count - 1;
    const char *cmd = tokens[0];
    if (strcmp(cmd, "CREATE") == 0) {
        apply_mutation(store, hist, "CREATE", args, argc, out);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        apply_mutation(store, hist, "UPDATE", args, argc, out);
    } else if (strcmp(cmd, "ASSIGN") == 0) {
        apply_mutation(store, hist, "ASSIGN", args, argc, out);
    } else if (strcmp(cmd, "ESCALATE") == 0) {
        apply_mutation(store, hist, "ESCALATE", args, argc, out);
    } else if (strcmp(cmd, "PURGE") == 0) {
        apply_mutation(store, hist, "PURGE", args, argc, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        Ticket snapshot[MAX_TICKETS];
        int restored;
        if (argc != 0) {
            outcome_fail(out, "ERR SYNTAX");
        } else {
            restored = history_undo(hist, snapshot);
            if (restored < 0) {
                outcome_fail(out, "ERR UNDO_EMPTY");
            } else {
                store_restore(store, snapshot, restored);
                char line[MAX_LINE_LEN];
                outcome_init(out, 1);
                snprintf(line, sizeof line, "OK UNDO %d", restored);
                outcome_add(out, line);
            }
        }
    } else if (strcmp(cmd, "QUERY") == 0) {
        run_query(store, args, argc, out);
    } else if (strcmp(cmd, "TOP") == 0) {
        run_top(store, args, argc, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (argc != 0) {
            outcome_fail(out, "ERR SYNTAX");
        } else {
            build_stats(store, out);
        }
    } else {
        outcome_fail(out, "ERR SYNTAX");
    }
}

int run_main(void) {
    static Store store;
    static History hist;
    static Outcome out;
    char buffer[1024];
    char **tokens;
    int count = 0;
    int index = 0;
    char *token_list[MAX_TOKENS];
    tokens = token_list;
    store_init(&store, MAX_TICKETS);
    history_init(&hist, MAX_HISTORY);
    while (fgets(buffer, sizeof buffer, stdin) != NULL) {
        count = tokenize(buffer, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, count, &out);
        index = 0;
        while (index < out.count) {
            printf("%s\n", out.lines[index]);
            index += 1;
        }
    }
    return 0;
}

int main(void) {
    return run_main();
}
