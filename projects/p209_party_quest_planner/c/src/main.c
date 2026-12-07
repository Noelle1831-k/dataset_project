#include "app.h"

static void upper_copy(char *dest, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dest[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    dest[i] = '\0';
}

int main(void) {
    State state;
    History hist;
    char line[1024];
    state_init(&state);
    history_clear(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tok[MAX_TOKENS];
        int n = tokenize(line, tok, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        char command[16];
        upper_copy(command, sizeof(command), tok[0]);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "INIT") == 0) {
            if (n != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            state_init(&state);
            history_clear(&hist);
            printf("OK INIT\n");
            continue;
        }
        if (strcmp(command, "MEMBER") == 0) {
            cmd_member(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "QUEST") == 0) {
            cmd_quest(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "ASSIGN") == 0) {
            cmd_assign(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "TICK") == 0) {
            cmd_tick(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "EVAL") == 0) {
            cmd_eval(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "LIST") == 0) {
            cmd_list(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "RANK") == 0) {
            cmd_rank(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "STATS") == 0) {
            cmd_stats(&state, &hist, tok, n);
            continue;
        }
        if (strcmp(command, "UNDO") == 0) {
            cmd_undo(&state, &hist, tok, n);
            continue;
        }
        printf("ERR SYNTAX\n");
    }
    return 0;
}
