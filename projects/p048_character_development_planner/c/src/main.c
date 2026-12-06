#include "app.h"

static void uppercase(const char *source, char *target, size_t size) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        target[index] = ch;
        index += 1;
    }
    target[index] = '\0';
}

static void dispatch(PlannerState *state, History *history,
                     const char *verb, char words[][MAX_TOKEN], int count) {
    if (strcmp(verb, "INIT") == 0) {
        cmd_init(state, history, words, count);
    } else if (strcmp(verb, "ADD") == 0) {
        cmd_add(state, history, words, count);
    } else if (strcmp(verb, "PLAN") == 0) {
        cmd_plan(state, history, words, count);
    } else if (strcmp(verb, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        int action = ACTION_NONE;
        if (!history_undo(history, state, &action)) {
            printf("ERR EMPTY\n");
            return;
        }
        printf("OK UNDO %s\n", history_label(action));
    } else if (strcmp(verb, "LIST") == 0) {
        cmd_list(state, words, count);
    } else if (strcmp(verb, "TOP") == 0) {
        cmd_top(state, words, count);
    } else if (strcmp(verb, "STATS") == 0) {
        cmd_stats(state, words, count);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    PlannerState state;
    History history;
    char line[1024];
    char words[MAX_TOKENS][MAX_TOKEN];
    char verb[16];
    state_init(&state);
    history_clear(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_words(line, words, MAX_TOKENS);
        if (count <= 0) {
            continue;
        }
        uppercase(words[0], verb, sizeof(verb));
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        dispatch(&state, &history, verb, words, count);
    }
    return 0;
}
