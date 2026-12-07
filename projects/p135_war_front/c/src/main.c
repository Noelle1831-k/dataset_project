#include "app.h"

static void handle_init(World *world, char *tokens[], int ntok) {
    int vals[3];
    if (!parse_args(tokens, ntok, 3, vals)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!in_range(vals[0], 0, MAX_GOLD)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(vals[1], 0, MAX_SUPPLY)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(vals[2], 1, 1000)) {
        printf("ERR RANGE\n");
        return;
    }
    store_reset(world, vals[0], vals[1], vals[2]);
    printf("OK INIT %d %d %d\n", vals[0], vals[1], vals[2]);
}

static void handle_query(World *world, char *tokens[], int ntok) {
    if (ntok != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int value = 0;
    if (!parse_int(tokens[2], &value)) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(tokens[1], "SECTOR") != 0 && strcmp(tokens[1], "TOP") != 0) {
        printf("ERR ARGS\n");
        return;
    }
    print_query(world, tokens[1], value);
}

static void dispatch(World *world, char *tokens[], int ntok) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(world, tokens, ntok);
        return;
    }
    if (!world->initialized) {
        printf("ERR STATE\n");
        return;
    }
    if (strcmp(cmd, "RECRUIT") == 0) {
        int vals[1];
        if (!parse_args(tokens, ntok, 1, vals)) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_recruit(world, vals[0]);
        return;
    }
    if (strcmp(cmd, "DEPLOY") == 0) {
        int vals[2];
        if (!parse_args(tokens, ntok, 2, vals)) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_deploy(world, vals[0], vals[1]);
        return;
    }
    if (strcmp(cmd, "STEP") == 0) {
        if (ntok != 1) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_step(world);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (ntok != 1) {
            printf("ERR ARGS\n");
            return;
        }
        int depth = 0;
        int turn = 0;
        if (!history_undo(world, &depth, &turn)) {
            printf("ERR NO_UNDO\n");
            return;
        }
        printf("OK UNDO %d %d\n", depth, turn);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        if (ntok != 1) {
            printf("ERR ARGS\n");
            return;
        }
        print_state(world);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (ntok != 1) {
            printf("ERR ARGS\n");
            return;
        }
        print_stats(world);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        handle_query(world, tokens, ntok);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    World world;
    store_init(&world);
    char line[512];
    char *tokens[16];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = tokenize_line(line, tokens, 16);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&world, tokens, ntok);
    }
    return 0;
}
