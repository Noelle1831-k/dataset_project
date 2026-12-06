#include "app.h"

static void upper_word(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
        i += 1;
    }
}

static int run_mutation(State *state, History *hist, const char *word,
                        const Tokens *tokens) {
    State *snap = snapshot_state(state);
    int ok = 0;
    if (strcmp(word, "EVENT") == 0) {
        ok = cmd_event(state, tokens);
    } else if (strcmp(word, "PLAYER") == 0) {
        ok = cmd_player(state, tokens);
    } else if (strcmp(word, "GAME") == 0) {
        ok = cmd_game(state, tokens);
    } else if (strcmp(word, "JOIN") == 0) {
        ok = cmd_join(state, tokens);
    } else if (strcmp(word, "LEAVE") == 0) {
        ok = cmd_leave(state, tokens);
    } else if (strcmp(word, "ASSIGN") == 0) {
        ok = cmd_assign(state, tokens);
    }
    if (ok) {
        history_record(hist, word, snap);
    } else {
        free(snap);
    }
    return ok;
}

int main(void) {
    static State state;
    static History hist;
    init_state(&state);
    memset(&hist, 0, sizeof(History));
    char line[LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.argc == 0) {
            continue;
        }
        char word[TOK_CAP];
        copy_text(word, TOK_CAP, tokens.argv[0]);
        upper_word(word);
        if (strcmp(word, "QUIT") == 0) {
            break;
        }
        if (strcmp(word, "STATS") == 0) {
            if (tokens.argc != 1) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            cmd_stats(&state, &hist);
            continue;
        }
        if (strcmp(word, "UNDO") == 0) {
            if (tokens.argc != 1) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            history_undo(&hist, &state);
            continue;
        }
        if (strcmp(word, "QUERY") == 0) {
            cmd_query(&state, &tokens);
            continue;
        }
        if (strcmp(word, "RECOMMEND") == 0) {
            cmd_recommend(&state, &tokens);
            continue;
        }
        if (strcmp(word, "EVENT") == 0 || strcmp(word, "PLAYER") == 0 ||
            strcmp(word, "GAME") == 0 || strcmp(word, "JOIN") == 0 ||
            strcmp(word, "LEAVE") == 0 || strcmp(word, "ASSIGN") == 0) {
            run_mutation(&state, &hist, word, &tokens);
            continue;
        }
        printf("ERR UNKNOWN_CMD\n");
    }
    int i = 0;
    while (i < hist.count) {
        free(hist.entries[i].snap);
        i += 1;
    }
    return 0;
}
