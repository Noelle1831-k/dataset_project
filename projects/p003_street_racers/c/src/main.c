#include "../src/app.h"

static void print_state(const Race *race, const History *hist) {
    printf("STATE track=%d cars=%d tick=%d actions=%d undo=%d heat_limit=%d\n",
        race->track_len, race->car_count, race->tick, race->actions,
        hist->depth, race->heat_limit);
}

const char *dispatch(Race *race, History *hist, char **parts, int count) {
    const char *cmd = parts[0];
    if (strcmp(cmd, "INIT") == 0) {
        const char *err = handle_init(race, parts, count);
        if (err == NULL) {
            history_clear(hist);
        }
        return err;
    }
    if (strcmp(cmd, "ADD") == 0) {
        history_record(hist, race);
        const char *err = handle_add(race, parts, count);
        if (err != NULL) {
            history_discard(hist);
        }
        return err;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        history_record(hist, race);
        const char *err = handle_move(race, parts, count);
        if (err != NULL) {
            history_discard(hist);
        }
        return err;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return handle_undo(race, hist, parts, count);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return handle_rank(race, parts, count);
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return handle_query(race, parts, count);
    }
    if (strcmp(cmd, "EVAL") == 0) {
        return handle_eval(race, parts, count);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return handle_stats(race, parts, count);
    }
    if (strcmp(cmd, "STATE") == 0) {
        if (!race->initialized) {
            return "ERR STATE";
        }
        if (count != 1) {
            return "ERR ARG";
        }
        print_state(race, hist);
        return NULL;
    }
    return "ERR CMD";
}

int main(void) {
    static Race race;
    static History hist;
    char line[512];
    char *parts[MAX_TOKENS];
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, parts, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            break;
        }
        const char *err = dispatch(&race, &hist, parts, count);
        if (err != NULL) {
            printf("%s\n", err);
        }
    }
    return 0;
}
