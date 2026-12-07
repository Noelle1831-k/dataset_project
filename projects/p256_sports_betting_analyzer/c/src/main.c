#include "app.h"

static void upper_text(char *text) {
    for (int index = 0; text[index] != '\0'; index += 1) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
    }
}

static void set_message(char *message, const char *text) {
    snprintf(message, 160, "%s", text);
}

static void handle_predict(State *state, char tokens[][MAX_TOKEN], int count, char *message) {
    if (!state->initialized) {
        set_message(message, "ERR STATE");
        return;
    }
    if (count != 2 || !valid_id(tokens[1])) {
        set_message(message, "ERR ARG");
        return;
    }
    Match *match = find_match(state, tokens[1]);
    if (match == NULL) {
        set_message(message, "ERR NOTFOUND");
        return;
    }
    Prediction values = prediction(match);
    Candidate items[3];
    build_candidates(&values, match, items);
    Candidate best;
    best_candidate(items, &best);
    snprintf(message, 160, "PREDICT %s %d %d %d %c %d %d", match->mid, values.p_home,
             values.p_draw, values.p_away, best.out, best.odds, best.ev);
}

int main(void) {
    static History history;
    State state = new_state();
    history_init(&history);
    char line[2048];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char message[160];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        upper_text(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        bool mutation = strcmp(tokens[0], "INIT") == 0 || strcmp(tokens[0], "MATCH") == 0 ||
                        strcmp(tokens[0], "BET") == 0 || strcmp(tokens[0], "SETTLE") == 0;
        if (mutation) {
            State snapshot = state;
            bool okay = false;
            if (strcmp(tokens[0], "INIT") == 0) {
                okay = apply_init(&state, tokens, count, message);
            } else if (strcmp(tokens[0], "MATCH") == 0) {
                okay = apply_match(&state, tokens, count, message);
            } else if (strcmp(tokens[0], "BET") == 0) {
                okay = apply_bet(&state, tokens, count, message);
            } else {
                okay = apply_settle(&state, tokens, count, message);
            }
            if (okay) {
                history_push(&history, tokens[0], &snapshot);
            }
            printf("%s\n", message);
            continue;
        }
        if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            char label[8];
            State snapshot;
            if (!history_pop(&history, label, &snapshot)) {
                printf("ERR NO_UNDO\n");
                continue;
            }
            state = snapshot;
            if (state.initialized) {
                printf("OK UNDO %s %lld\n", label, state.bankroll);
            } else {
                printf("OK UNDO %s UNINIT\n", label);
            }
            continue;
        }
        if (strcmp(tokens[0], "PREDICT") == 0) {
            handle_predict(&state, tokens, count, message);
            printf("%s\n", message);
            continue;
        }
        if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
            } else if (!state.initialized) {
                printf("ERR STATE\n");
            } else {
                summarize(&state, message, sizeof(message));
                printf("%s\n", message);
            }
            continue;
        }
        printf("ERR UNKNOWN\n");
    }
    return 0;
}
