#include "app.h"

void dispatch(Store *store, History *hist, char **tokens, int ntokens) {
    const char *verb = tokens[0];
    Outcome outcome;
    int handled = 1;
    memset(&outcome, 0, sizeof(outcome));
    if (strcmp(verb, "ADD") == 0) {
        outcome = mut_add(store, tokens, ntokens);
    } else if (strcmp(verb, "UPDATE") == 0) {
        outcome = mut_update(store, tokens, ntokens);
    } else if (strcmp(verb, "TAG") == 0) {
        outcome = mut_tag(store, tokens, ntokens);
    } else if (strcmp(verb, "UNTAG") == 0) {
        outcome = mut_untag(store, tokens, ntokens);
    } else if (strcmp(verb, "RESOLVE") == 0) {
        outcome = mut_resolve(store, tokens, ntokens);
    } else if (strcmp(verb, "REOPEN") == 0) {
        outcome = mut_reopen(store, tokens, ntokens);
    } else if (strcmp(verb, "DEL") == 0) {
        outcome = mut_del(store, tokens, ntokens);
    } else {
        handled = 0;
    }
    if (handled) {
        if (outcome.err[0] != '\0') {
            printf("ERR %s\n", outcome.err);
            return;
        }
        if (outcome.has_inverse) {
            history_push(hist, outcome.action, outcome.id, &outcome.inv);
        } else {
            history_push(hist, outcome.action, outcome.id, NULL);
        }
        printf("%s\n", outcome.reply);
        return;
    }
    if (strcmp(verb, "GET") == 0) {
        cmd_get(store, tokens, ntokens);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        cmd_query(store, tokens, ntokens);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        cmd_rank(store, tokens, ntokens);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        cmd_stats(store, tokens, ntokens);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        cmd_undo(store, hist, tokens, ntokens);
        return;
    }
    if (strcmp(verb, "HISTORY") == 0) {
        cmd_history(hist, tokens, ntokens);
        return;
    }
    if (strcmp(verb, "DEPTH") == 0) {
        cmd_depth(hist);
        return;
    }
    printf("ERR CMD\n");
}

void run_stream(FILE *input) {
    char line[MAX_LINE];
    char *tokens[MAX_TOKENS];
    Store store;
    History hist;
    int ntokens = 0;
    store_init(&store);
    history_init(&hist);
    while (fgets(line, sizeof(line), input) != NULL) {
        ntokens = split_tokens(line, tokens, MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, ntokens);
    }
}

int main(void) {
    run_stream(stdin);
    return 0;
}
