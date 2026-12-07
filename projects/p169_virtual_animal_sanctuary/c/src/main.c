#include "app.h"

static void upper_command(char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
    }
}

static void dispatch(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    buf_reset(out);
    if (strcmp(tokens[0], "RESCUE") == 0) {
        rescue(state, tokens, ntok, out, cap);
    } else if (strcmp(tokens[0], "CARE") == 0) {
        care(state, tokens, ntok, out, cap);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        move_animal(state, tokens, ntok, out, cap);
    } else if (strcmp(tokens[0], "RELEASE") == 0) {
        release_animal(state, tokens, ntok, out, cap);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        undo(state, out, cap);
    } else if (strcmp(tokens[0], "LIST") == 0) {
        list_animals(state, tokens, ntok, out, cap);
    } else if (strcmp(tokens[0], "TOP") == 0) {
        top(state, tokens, ntok, out, cap);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        stats(state, tokens, ntok, out, cap);
    } else {
        buf_add(out, cap, "ERR UNKNOWN");
    }
}

int main(void) {
    State state = new_state();
    char line[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char out[OUTPUT_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        upper_command(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            printf("BYE %d\n", state.steps);
            return 0;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            if (ntok != 3) {
                printf("ERR ARGS\n");
                continue;
            }
            int capacity = 0;
            int food = 0;
            if (!parse_range(tokens[1], 1, 50, &capacity) ||
                !parse_range(tokens[2], 0, 500, &food)) {
                printf("ERR RANGE\n");
                continue;
            }
            state = init_state(capacity, food);
            printf("OK INIT %d %d\n", capacity, food);
            continue;
        }
        if (!state.initialized) {
            printf("ERR NOT_INIT\n");
            continue;
        }
        dispatch(&state, tokens, ntok, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
