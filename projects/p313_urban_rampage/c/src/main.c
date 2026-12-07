#include "app.h"

static void handle_init(World *world, History *hist, char *tokens[], int ntokens) {
    if (ntokens != 4) {
        printf("ERR INIT_ARGS\n");
        return;
    }
    int seed = 0;
    int capacity = 0;
    int limit = 0;
    if (!parse_range(tokens[1], -1000000, 1000000000, &seed)) {
        printf("ERR INIT_ARGS\n");
        return;
    }
    if (!parse_range(tokens[2], 1, 64, &capacity)) {
        printf("ERR INIT_RANGE\n");
        return;
    }
    if (!parse_range(tokens[3], 0, MAX_HEAT, &limit)) {
        printf("ERR INIT_RANGE\n");
        return;
    }
    world_reset(world, seed, capacity, limit);
    history_clear(hist);
    printf("OK INIT %d %d\n", capacity, limit);
}

static void handle_undo(World *world, History *hist, char *tokens[], int ntokens) {
    if (ntokens != 2) {
        printf("ERR UNDO_ARGS\n");
        return;
    }
    int count = 0;
    if (!parse_range(tokens[1], 1, UNDO_MAX, &count)) {
        printf("ERR UNDO_RANGE\n");
        return;
    }
    if (history_depth(hist) == 0) {
        printf("ERR UNDO_EMPTY\n");
        return;
    }
    int applied = history_undo(hist, count, world);
    printf("OK UNDO %d %d\n", applied, history_depth(hist));
}

bool dispatch(World *world, History *hist, const char *line) {
    char scratch[4096];
    char *tokens[MAX_TOKENS];
    int ntokens = tokenize(line, tokens, scratch, MAX_TOKENS);
    if (ntokens == 0) {
        return true;
    }
    const char *cmd = tokens[0];
    if (strcmp(cmd, "QUIT") == 0) {
        return false;
    }
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(world, hist, tokens, ntokens);
        return true;
    }
    if (!world->has_init) {
        printf("ERR NO_INIT\n");
        return true;
    }
    if (strcmp(cmd, "ADD") == 0) {
        District node;
        const char *err = parse_add(tokens + 1, ntokens - 1, &node);
        if (err != NULL) {
            printf("%s\n", err);
            return true;
        }
        apply_add(world, &node, hist);
        return true;
    }
    if (strcmp(cmd, "ACT") == 0) {
        int id = 0;
        int mag = 0;
        char *kind = NULL;
        const char *err = parse_act(tokens + 1, ntokens - 1, &id, &kind, &mag);
        if (err != NULL) {
            printf("%s\n", err);
            return true;
        }
        apply_act(world, id, kind, mag, hist);
        return true;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(world, hist, tokens, ntokens);
        return true;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        query_dispatch(world, tokens, ntokens);
        return true;
    }
    if (strcmp(cmd, "RANK") == 0) {
        rank_cmd(world, tokens, ntokens);
        return true;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (ntokens != 1) {
            printf("ERR STATS_ARGS\n");
            return true;
        }
        print_stats(world);
        return true;
    }
    if (strcmp(cmd, "STATE") == 0) {
        if (ntokens != 1) {
            printf("ERR STATE_ARGS\n");
            return true;
        }
        print_state(world, hist);
        return true;
    }
    printf("ERR UNKNOWN_CMD\n");
    return true;
}

int main(void) {
    World world;
    History hist;
    world_reset(&world, 0, 0, 0);
    history_clear(&hist);
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (!dispatch(&world, &hist, line)) {
            break;
        }
    }
    return 0;
}
