#include "app.h"

static void dispatch(World *world, char **toks, int ntok) {
    const char *command = toks[0];
    if (strcmp(command, "USER") == 0) {
        handle_user(world, toks, ntok);
    } else if (strcmp(command, "LOG") == 0) {
        handle_log(world, toks, ntok);
    } else if (strcmp(command, "UPD") == 0) {
        handle_upd(world, toks, ntok);
    } else if (strcmp(command, "DEL") == 0) {
        handle_del(world, toks, ntok);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(world, toks, ntok);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(world, toks, ntok);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(world, toks, ntok);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(world, toks, ntok);
    } else if (strcmp(command, "REC") == 0) {
        handle_rec(world, toks, ntok);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    World world;
    char line[4096];
    char *toks[MAX_TOKENS];
    int ntok = 0;
    int stop = 0;
    world_init(&world);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        ntok = tokenize(line, toks, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(toks[0], "EOF") == 0 || strcmp(toks[0], "QUIT") == 0) {
            stop = 1;
            continue;
        }
        dispatch(&world, toks, ntok);
    }
    return 0;
}
