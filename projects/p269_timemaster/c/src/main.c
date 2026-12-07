#include "app.h"

static void handle_report(State *st, History *hist, char *toks[], int n) {
    int k = 0;
    if (n < 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(toks[1], "LIST") == 0) {
        if (n != 3) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_tag_filter(toks[2])) {
            printf("ERR TAG\n");
            return;
        }
        cmd_list(st, toks[2]);
        return;
    }
    if (strcmp(toks[1], "RANK") == 0) {
        if (n != 3) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_int(toks[2], 1, 1000, &k)) {
            printf("ERR K\n");
            return;
        }
        cmd_rank(st, k);
        return;
    }
    if (strcmp(toks[1], "STATS") == 0) {
        if (n != 2) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_stats(st);
        return;
    }
    if (strcmp(toks[1], "TAGS") == 0) {
        if (n != 2) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_tags(st);
        return;
    }
    if (strcmp(toks[1], "STATE") == 0) {
        if (n != 2) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_state(st, hist);
        return;
    }
    printf("ERR MODE\n");
}

int main(void) {
    static State st;
    static History hist;
    char buffer[512];
    char label[8];
    bool has_state = false;
    int cap = 0;
    hist.count = 0;
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (is_blank(buffer)) {
            continue;
        }
        char *toks[MAX_TOKENS];
        int n = tokenize(buffer, toks, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        if (strcmp(toks[0], "INIT") == 0) {
            if (n != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            if (!parse_int(toks[1], 1, 1440, &cap)) {
                printf("ERR INIT_CAP\n");
                continue;
            }
            history_clear(&hist);
            state_init(&st, cap);
            has_state = true;
            printf("OK INIT %d\n", cap);
            continue;
        }
        if (!has_state) {
            printf("ERR NO_INIT\n");
            continue;
        }
        if (strcmp(toks[0], "ADD") == 0) {
            cmd_add(&st, &hist, &toks[1], n - 1);
        } else if (strcmp(toks[0], "UPDATE") == 0) {
            cmd_update(&st, &hist, &toks[1], n - 1);
        } else if (strcmp(toks[0], "DEL") == 0) {
            cmd_del(&st, &hist, &toks[1], n - 1);
        } else if (strcmp(toks[0], "STEP") == 0) {
            cmd_step(&st, &hist, &toks[1], n - 1);
        } else if (strcmp(toks[0], "UNDO") == 0) {
            if (n != 1) {
                printf("ERR ARGS\n");
            } else if (!history_undo(&st, &hist, label)) {
                printf("ERR UNDO_EMPTY\n");
            } else {
                printf("OK UNDO %s\n", label);
            }
        } else if (strcmp(toks[0], "REPORT") == 0) {
            handle_report(&st, &hist, toks, n);
        } else {
            printf("ERR SYNTAX\n");
        }
    }
    history_clear(&hist);
    return 0;
}
