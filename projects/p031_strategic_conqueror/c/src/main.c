#include "app.h"

static void dispatch(World *w, History *h, Tokens *t, char *out) {
    char cmd[NAME_LEN];
    strncpy(cmd, t->tok[0], NAME_LEN - 1);
    cmd[NAME_LEN - 1] = '\0';
    to_upper(cmd);
    if (strcmp(cmd, "INIT") == 0) {
        do_init(w, h, t, out);
        return;
    }
    if (strcmp(cmd, "RECRUIT") == 0) {
        do_recruit(w, h, t, out);
        return;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        do_move(w, h, t, out);
        return;
    }
    if (strcmp(cmd, "ATTACK") == 0) {
        do_attack(w, h, t, out);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (t->n != 1) {
            strcpy(out, "ERR ARGS");
            return;
        }
        do_undo(w, h, out);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        do_state(w, t, out);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        do_query(w, t, out);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (t->n != 1) {
            strcpy(out, "ERR ARGS");
            return;
        }
        do_stats(w, out);
        return;
    }
    strcpy(out, "ERR CMD");
}

static bool process_line(World *w, History *h, const char *line) {
    Tokens t;
    tokenize(line, &t);
    if (t.n == 0) {
        return true;
    }
    char cmd[NAME_LEN];
    strncpy(cmd, t.tok[0], NAME_LEN - 1);
    cmd[NAME_LEN - 1] = '\0';
    to_upper(cmd);
    if (strcmp(cmd, "QUIT") == 0) {
        return false;
    }
    char out[OUT_LEN];
    dispatch(w, h, &t, out);
    printf("%s\n", out);
    return true;
}

int run_engine(void) {
    World w;
    History h;
    w_init(&w);
    history_init(&h);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!process_line(&w, &h, line)) {
            break;
        }
    }
    return 0;
}

int main(void) {
    return run_engine();
}
