#include "app.h"

static void handle_add(Store *store, History *history,
                       char tokens[][MAX_TOKEN], int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens[1];
    long long length = 0;
    int mask = 0;
    int flag = 0;
    int length_ok = parse_int(tokens[2], &length);
    int classes_ok = parse_classes(tokens[3], &mask);
    int flag_ok = parse_flag(tokens[4], &flag);
    if (!valid_name(name)) {
        printf("ERR NAME\n");
    } else if (!length_ok || length < 4 || length > 128) {
        printf("ERR LENGTH\n");
    } else if (!classes_ok) {
        printf("ERR CLASSES\n");
    } else if (!flag_ok) {
        printf("ERR FLAG\n");
    } else {
        const char *error = add_profile(store, history, name, (int)length, mask, flag);
        if (error != NULL) {
            printf("%s\n", error);
        } else {
            printf("OK ADD %s\n", name);
        }
    }
}

static void handle_update(Store *store, History *history,
                          char tokens[][MAX_TOKEN], int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens[1];
    long long length = 0;
    int mask = 0;
    int flag = 0;
    int length_ok = parse_int(tokens[2], &length);
    int classes_ok = parse_classes(tokens[3], &mask);
    int flag_ok = parse_flag(tokens[4], &flag);
    if (!valid_name(name)) {
        printf("ERR NAME\n");
    } else if (!length_ok || length < 4 || length > 128) {
        printf("ERR LENGTH\n");
    } else if (!classes_ok) {
        printf("ERR CLASSES\n");
    } else if (!flag_ok) {
        printf("ERR FLAG\n");
    } else {
        const char *error = update_profile(store, history, name, (int)length, mask, flag);
        if (error != NULL) {
            printf("%s\n", error);
        } else {
            printf("OK UPDATE %s\n", name);
        }
    }
}

static void handle_generate(Store *store, Stats *stats,
                            char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens[1];
    long long requested = 0;
    if (!valid_name(name)) {
        printf("ERR NAME\n");
        return;
    }
    if (!parse_int(tokens[2], &requested) || requested < 1 || requested > 50) {
        printf("ERR COUNT\n");
        return;
    }
    int amount = (int)requested;
    char passwords[50][MAX_PASSWORD];
    const char *error = generate_passwords(store, name, amount, stats, passwords);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    int index = 0;
    while (index < amount) {
        printf("PASS %s %s\n", name, passwords[index]);
        index += 1;
    }
    printf("OK GEN %s %d\n", name, amount);
}

static void handle_list(Store *store, char tokens[][MAX_TOKEN], int count) {
    if (count > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *mode = count == 1 ? "all" : tokens[1];
    if (strcmp(mode, "all") != 0 && strcmp(mode, "u") != 0 &&
        strcmp(mode, "l") != 0 && strcmp(mode, "d") != 0 &&
        strcmp(mode, "s") != 0 && strcmp(mode, "clean") != 0) {
        printf("ERR ARG\n");
        return;
    }
    Profile items[MAX_PROFILES];
    int found = query_filtered(store, mode, items);
    int index = 0;
    while (index < found) {
        char item[MAX_TOKEN];
        format_item(&items[index], item);
        printf("%s\n", item);
        index += 1;
    }
    printf("OK LIST %d\n", found);
}

static void handle_rank(Store *store, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long requested = 0;
    if (!parse_int(tokens[1], &requested) || requested < 1 || requested > MAX_PROFILES) {
        printf("ERR COUNT\n");
        return;
    }
    int limit = (int)requested;
    Profile items[MAX_PROFILES];
    int found = ranking_top(store, limit, items);
    int index = 0;
    while (index < found) {
        printf("RANK %d %s %d\n", index + 1, items[index].name,
               ranking_capacity(&items[index]));
        index += 1;
    }
    printf("OK RANK %d\n", found);
}

static void handle_stats(Store *store, Stats *stats, int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long mean = stats->total == 0 ? 0 : stats->total_length / stats->total;
    long long low = stats->max_score < 0 ? 0 : stats->min_score;
    long long high = stats->max_score < 0 ? 0 : stats->max_score;
    printf("STATS profiles=%d generated=%lld mean_len=%lld median_len=%lld min_score=%lld max_score=%lld\n",
           store->count, stats->total, mean, stats_median_length(stats), low, high);
}

static void handle_undo(Store *store, History *history, int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    Snapshot snapshot;
    if (!history_undo(history, store, &snapshot)) {
        printf("ERR EMPTY\n");
    } else {
        printf("UNDO %s %s\n", snapshot.action, snapshot.name);
    }
}

static int dispatch(Store *store, History *history, Stats *stats, char *line) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count = tokenize_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
        return 1;
    }
    const char *command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        return 0;
    }
    if (strcmp(command, "SEED") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
        } else {
            long long seed = 0;
            if (!parse_int(tokens[1], &seed) || seed < 1 || seed > 2147483647LL) {
                printf("ERR SEED\n");
            } else {
                store_reset_seed(store, (int)seed);
                printf("OK SEED %lld\n", seed);
            }
        }
    } else if (strcmp(command, "ADD") == 0) {
        handle_add(store, history, tokens, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        handle_update(store, history, tokens, count);
    } else if (strcmp(command, "DEL") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
        } else if (!valid_name(tokens[1])) {
            printf("ERR NAME\n");
        } else {
            const char *error = delete_profile(store, history, tokens[1]);
            if (error != NULL) {
                printf("%s\n", error);
            } else {
                printf("OK DEL %s\n", tokens[1]);
            }
        }
    } else if (strcmp(command, "GEN") == 0) {
        handle_generate(store, stats, tokens, count);
    } else if (strcmp(command, "CHECK") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
        } else if (!valid_password(tokens[1])) {
            printf("ERR PASSWORD\n");
        } else {
            PasswordInfo info = analyze_password(tokens[1]);
            printf("CHECK %d %d %d %d\n", info.score, info.classes,
                   info.unique, info.ambiguous);
        }
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(store, tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(store, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(store, stats, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, history, count);
    } else {
        printf("ERR UNKNOWN\n");
    }
    return 1;
}

int main(void) {
    Store store;
    History history;
    Stats stats;
    store_init(&store);
    history_init(&history);
    stats_init(&stats);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!dispatch(&store, &history, &stats, line)) {
            break;
        }
    }
    return 0;
}
