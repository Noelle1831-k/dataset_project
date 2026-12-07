#include "app.h"

static int is_mutating(const char *verb) {
    return strcmp(verb, "INIT") == 0 || strcmp(verb, "MOVE") == 0 ||
           strcmp(verb, "ACT") == 0 || strcmp(verb, "STEP") == 0 ||
           strcmp(verb, "EXTRACT") == 0;
}

static int dispatch(World *w, char **tok, int n, Buffer *out, const char **err) {
    char verb[32];
    to_upper(tok[0], verb);
    if (is_mutating(verb)) {
        int ok = 0;
        snapshot_push(w);
        if (strcmp(verb, "INIT") == 0) {
            ok = cmd_init(w, tok, n, out, err);
        } else if (strcmp(verb, "MOVE") == 0) {
            ok = cmd_move(w, tok, n, out, err);
        } else if (strcmp(verb, "ACT") == 0) {
            ok = cmd_act(w, tok, n, out, err);
        } else if (strcmp(verb, "STEP") == 0) {
            ok = cmd_step(w, tok, n, out, err);
        } else {
            ok = cmd_extract(w, tok, n, out, err);
        }
        if (!ok) {
            snapshot_discard(w);
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "UNDO") == 0) {
        return cmd_undo(w, tok, n, out, err);
    }
    if (strcmp(verb, "STATE") == 0) {
        return cmd_state(w, tok, n, out, err);
    }
    if (strcmp(verb, "QUERY") == 0) {
        return cmd_query(w, tok, n, out, err);
    }
    if (strcmp(verb, "RANK") == 0) {
        return cmd_rank(w, tok, n, out, err);
    }
    if (strcmp(verb, "STATS") == 0) {
        return cmd_stats(w, tok, n, out, err);
    }
    *err = "CMD";
    return 0;
}

int main(void) {
    World world;
    char line[1024];
    int printed = 0;
    world_init(&world);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tok[MAX_TOKENS];
        Buffer out;
        const char *err = NULL;
        int n = tokenize_line(line, tok, MAX_TOKENS);
        char verb[32];
        if (n == 0) {
            continue;
        }
        to_upper(tok[0], verb);
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        buffer_init(&out);
        if (printed != 0) {
            printf("\n");
        }
        if (dispatch(&world, tok, n, &out, &err)) {
            printf("%s", out.data);
        } else {
            printf("ERR %s", err == NULL ? "ARG" : err);
        }
        printed = 1;
    }
    if (printed != 0) {
        printf("\n");
    }
    return 0;
}
