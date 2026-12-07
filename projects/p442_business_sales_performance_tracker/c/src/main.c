#include "app.h"

static char history_output[OUT_SIZE];

const char *run_history(const Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 1) {
        return "ERR SYNTAX";
    }
    long long parsed = 0;
    const char *code = check_amount(tokens[1], 50, &parsed);
    if (code[0] != 'O') {
        return code;
    }
    int limit = (int)parsed;
    if (limit < 1) {
        return "ERR RANGE";
    }
    HistView rows[50];
    int total = recent_actions(ledger, limit, rows);
    if (total == 0) {
        return "NONE";
    }
    int used = 0;
    for (int i = 0; i < total; ++i) {
        char line[80];
        snprintf(line, sizeof(line), "%sH %d %s %s",
                 i > 0 ? "\n" : "", rows[i].seq, rows[i].kind, rows[i].key);
        int wrote = snprintf(history_output + used,
                             (size_t)(OUT_SIZE - used), "%s", line);
        if (wrote > 0) {
            used += wrote;
        }
    }
    return history_output;
}

const char *run_undo(Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    (void)tokens;
    if (arity(count) != 0) {
        return "ERR SYNTAX";
    }
    char kind[16];
    char key[IDENT_MAX + 1];
    if (!undo_last(ledger, kind, key)) {
        return "ERR EMPTY";
    }
    static char output[64];
    snprintf(output, sizeof(output), "UNDO %s %s", kind, key);
    return output;
}

const char *dispatch(Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        return do_add(ledger, tokens, count);
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        return do_update(ledger, tokens, count);
    }
    if (strcmp(cmd, "DEL") == 0) {
        return do_del(ledger, tokens, count);
    }
    if (strcmp(cmd, "GOAL") == 0) {
        return do_goal(ledger, tokens, count);
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return run_query(ledger, tokens, count);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return run_rank(ledger, tokens, count);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return run_stats(ledger, tokens, count);
    }
    if (strcmp(cmd, "HISTORY") == 0) {
        return run_history(ledger, tokens, count);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return run_undo(ledger, tokens, count);
    }
    return "ERR UNKNOWN";
}

int execute_stream(FILE *input, Ledger *ledger) {
    char line[2048];
    while (fgets(line, sizeof(line), input) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        const char *result = dispatch(ledger, tokens, count);
        printf("%s\n", result);
    }
    return 0;
}

int main(void) {
    Ledger ledger;
    memset(&ledger, 0, sizeof(ledger));
    return execute_stream(stdin, &ledger);
}
