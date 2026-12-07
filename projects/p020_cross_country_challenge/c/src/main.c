#include "app.h"

static bool known_command(const char *command) {
    return strcmp(command, "INIT") == 0 || strcmp(command, "ADD") == 0 ||
           strcmp(command, "STEP") == 0 || strcmp(command, "UNDO") == 0 ||
           strcmp(command, "QUERY") == 0 || strcmp(command, "RANK") == 0 ||
           strcmp(command, "STATS") == 0 || strcmp(command, "QUIT") == 0;
}

static void handle_init(Race *race, History *history,
                        char args[][MAX_TOKEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    long long track_len = 0;
    if (!parse_int(args[0], &track_len)) {
        printf("ERR TYPE\n");
        return;
    }
    if (track_len < 1 || track_len > 1000000) {
        printf("ERR RANGE\n");
        return;
    }
    if (!history_push(history, race)) {
        printf("ERR HISTORY_FULL\n");
        return;
    }
    race_initialize(race, (int)track_len);
    printf("OK INIT %lld\n", track_len);
}

int main(void) {
    Race race;
    History history;
    race_init(&race);
    history_init(&history);
    char line[MAX_LINE + 2];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = 0;
        if (!tokenize_line(line, tokens, &count)) {
            printf("ERR LINE\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        int argc = count - 1;
        char (*args)[MAX_TOKEN] = tokens + 1;
        if (!known_command(command)) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        if (strcmp(command, "INIT") == 0) {
            handle_init(&race, &history, args, argc);
            continue;
        }
        if (!race.initialized) {
            printf("ERR NO_INIT\n");
            continue;
        }
        if (strcmp(command, "ADD") == 0) {
            add_vehicle(&race, &history, args, argc);
        } else if (strcmp(command, "STEP") == 0) {
            step_vehicle(&race, &history, args, argc);
        } else if (strcmp(command, "UNDO") == 0) {
            history_undo(&history, &race, args, argc);
        } else if (strcmp(command, "QUERY") == 0) {
            query_vehicle(&race, args, argc);
        } else if (strcmp(command, "RANK") == 0) {
            print_rank(&race, args, argc);
        } else if (strcmp(command, "STATS") == 0) {
            if (argc == 0) {
                print_stats(&race);
            } else {
                printf("ERR ARG_COUNT\n");
            }
        }
    }
    history_free(&history);
    return 0;
}
