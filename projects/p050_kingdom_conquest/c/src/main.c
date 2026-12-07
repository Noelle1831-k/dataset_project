#include "app.h"

static void handle_init(Kingdom *k, char tokens[][MAX_TOKEN], int count) {
    int gold;
    int food;
    int wood;
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tokens[1], 0, 1000000, &gold) ||
        !parse_int(tokens[2], 0, 1000000, &food) ||
        !parse_int(tokens[3], 0, 1000000, &wood)) {
        printf("ERR ARG\n");
        return;
    }
    kingdom_reset(k, gold, food, wood);
    printf("OK INIT gold=%d food=%d wood=%d tick=%d\n",
           k->gold, k->food, k->wood, k->tick);
}

static void handle_build(Kingdom *k, History *h, char tokens[][MAX_TOKEN], int count) {
    char kind[MAX_TOKEN];
    int index;
    int amount;
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    lower_token(tokens[1], kind, MAX_TOKEN);
    index = build_index(kind);
    if (index < 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(tokens[2], 1, 20, &amount)) {
        printf("ERR ARG\n");
        return;
    }
    mutation_build(k, h, index, amount);
}

static void handle_train(Kingdom *k, History *h, char tokens[][MAX_TOKEN], int count) {
    char unit[MAX_TOKEN];
    int index;
    int amount;
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    lower_token(tokens[1], unit, MAX_TOKEN);
    index = unit_index(unit);
    if (index < 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(tokens[2], 1, 50, &amount)) {
        printf("ERR ARG\n");
        return;
    }
    mutation_train(k, h, index, amount);
}

static void handle_tick(Kingdom *k, History *h, char tokens[][MAX_TOKEN], int count) {
    int ticks;
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tokens[1], 1, 500, &ticks)) {
        printf("ERR ARG\n");
        return;
    }
    mutation_tick(k, h, ticks);
}

static void handle_raid(Kingdom *k, History *h, char tokens[][MAX_TOKEN], int count) {
    int target_id;
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tokens[1], 1, TARGET_COUNT, &target_id)) {
        printf("ERR ARG\n");
        return;
    }
    mutation_raid(k, h, target_id);
}

static void handle_undo(Kingdom *k, History *h, char tokens[][MAX_TOKEN], int count) {
    int steps = 1;
    int restored;
    if (count > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (count == 2 && !parse_int(tokens[1], 1, MAX_HISTORY, &steps)) {
        printf("ERR ARG\n");
        return;
    }
    restored = history_undo(h, k, steps);
    if (restored == 0) {
        printf("ERR HISTORY\n");
        return;
    }
    printf("OK UNDO steps=%d tick=%d\n", restored, k->tick);
}

static void handle_rank(Kingdom *k, char tokens[][MAX_TOKEN], int count) {
    int limit = 3;
    if (count > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (count == 2 && !parse_int(tokens[1], 1, TARGET_COUNT, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    ranking_rank(k, limit);
}

static int dispatch(Kingdom *k, History *h, char tokens[][MAX_TOKEN], int count) {
    int command;
    if (count == 0) {
        return 0;
    }
    command = parse_command(tokens[0]);
    if (command == CMD_NONE) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (command == CMD_QUIT) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        return 1;
    }
    if (command == CMD_INIT) {
        handle_init(k, tokens, count);
        return 0;
    }
    if (!k->initialized) {
        printf("ERR STATE\n");
        return 0;
    }
    if (command == CMD_BUILD) {
        handle_build(k, h, tokens, count);
    } else if (command == CMD_TRAIN) {
        handle_train(k, h, tokens, count);
    } else if (command == CMD_TICK) {
        handle_tick(k, h, tokens, count);
    } else if (command == CMD_RAID) {
        handle_raid(k, h, tokens, count);
    } else if (command == CMD_UNDO) {
        handle_undo(k, h, tokens, count);
    } else if (command == CMD_QUERY) {
        query_dispatch(k, tokens, count);
    } else if (command == CMD_RANK) {
        handle_rank(k, tokens, count);
    } else if (command == CMD_STATS) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            analytics_stats(k);
        }
    }
    return 0;
}

int main(void) {
    Kingdom kingdom;
    History history;
    char line[4096];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    kingdom_init(&kingdom);
    history_clear(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count;
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        count = tokenize_line(line, tokens, MAX_TOKENS);
        if (dispatch(&kingdom, &history, tokens, count)) {
            break;
        }
    }
    return 0;
}
