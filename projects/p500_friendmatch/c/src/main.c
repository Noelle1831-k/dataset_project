#include "app.h"

static void handle_match(Store *store, char **args, int argc) {
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    int limit = 0;
    if (!parse_int(args[1], &limit) || limit < 1 || limit > 10) {
        printf("ERR K\n");
        return;
    }
    Profile *target = store_find(store, args[0]);
    if (target == NULL) {
        printf("ERR NO_USER\n");
        return;
    }
    MatchResult rows[MAX_PROFILES];
    int count = rank_matches(store, target, limit, rows, MAX_PROFILES);
    printf("MATCH %s %d\n", args[0], count);
    for (int i = 0; i < count; i += 1) {
        printf("M %d %s %d %d %d %d\n", i + 1, rows[i].id, rows[i].score,
               rows[i].shared, rows[i].same_city, rows[i].age_gap);
    }
    printf("END\n");
}

static void handle_search(Store *store, char **args, int argc) {
    if (argc != 3) {
        printf("ERR ARG\n");
        return;
    }
    char tags[MAX_INTERESTS][TAG_LEN + 1];
    int tag_count = 0;
    int min_age = 0;
    int max_age = 0;
    if (!parse_interests(args[0], tags, &tag_count)) {
        printf("ERR INTERESTS\n");
        return;
    }
    if (!parse_int(args[1], &min_age) || !parse_int(args[2], &max_age) ||
        min_age < 0 || max_age > 120) {
        printf("ERR RANGE\n");
        return;
    }
    if (min_age > max_age) {
        printf("ERR RANGE\n");
        return;
    }
    SearchResult rows[MAX_PROFILES];
    int count = search_candidates(store, tags, tag_count, min_age, max_age,
                                  rows, MAX_PROFILES);
    rank_search(rows, count);
    printf("SEARCH %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("S %d %s %d %d %s\n", i + 1, rows[i].id, rows[i].shared,
               rows[i].age, rows[i].city);
    }
    printf("END\n");
}

int main(void) {
    Store *store = (Store *)malloc(sizeof(Store));
    History *history = (History *)malloc(sizeof(History));
    if (store == NULL || history == NULL) {
        free(store);
        free(history);
        return 0;
    }
    store_init(store);
    history_init(history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[32];
        int argc = tokenize_line(line, tokens, 32);
        if (argc == 0) {
            continue;
        }
        char *command = tokens[0];
        char *args[32];
        for (int i = 1; i < argc; i += 1) {
            args[i - 1] = tokens[i];
        }
        if (strcmp(command, "QUIT") == 0) {
            if (argc != 1) {
                printf("ERR ARG\n");
            } else {
                break;
            }
        } else if (strcmp(command, "ADD") == 0) {
            char response[128];
            mutation_add(store, history, args, argc - 1, response, sizeof(response));
            printf("%s\n", response);
        } else if (strcmp(command, "UPDATE") == 0) {
            char response[128];
            mutation_update(store, history, args, argc - 1, response, sizeof(response));
            printf("%s\n", response);
        } else if (strcmp(command, "DELETE") == 0) {
            char response[128];
            mutation_delete(store, history, args, argc - 1, response, sizeof(response));
            printf("%s\n", response);
        } else if (strcmp(command, "MATCH") == 0) {
            handle_match(store, args, argc - 1);
        } else if (strcmp(command, "SEARCH") == 0) {
            handle_search(store, args, argc - 1);
        } else if (strcmp(command, "UNDO") == 0) {
            if (argc != 1) {
                printf("ERR ARG\n");
            } else {
                char action[64];
                if (history_undo(history, store, action, sizeof(action))) {
                    printf("OK UNDO %s\n", action);
                } else {
                    printf("ERR NO_HISTORY\n");
                }
            }
        } else if (strcmp(command, "STATS") == 0) {
            if (argc != 1) {
                printf("ERR ARG\n");
            } else {
                char response[512];
                compute_stats(store, response, sizeof(response));
                printf("%s\n", response);
            }
        } else {
            printf("ERR CMD\n");
        }
    }
    free(store);
    free(history);
    return 0;
}
