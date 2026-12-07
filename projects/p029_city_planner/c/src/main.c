#include "app.h"

static int is_known(const char *cmd) {
    const char *names[11] = {"INIT", "BUILD", "UPGRADE", "DEMOLISH", "STEP",
                             "UNDO", "QUERY", "LIST", "RANK", "STATS", "QUIT"};
    int i = 0;
    while (i < 11) {
        if (strcmp(cmd, names[i]) == 0) {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

static int is_mutating(const char *cmd) {
    return strcmp(cmd, "BUILD") == 0 || strcmp(cmd, "UPGRADE") == 0
        || strcmp(cmd, "DEMOLISH") == 0 || strcmp(cmd, "STEP") == 0;
}

static int run_mutation(City *city, const char *cmd, char **args, int nargs) {
    if (strcmp(cmd, "BUILD") == 0) {
        return do_build(city, args, nargs);
    }
    if (strcmp(cmd, "UPGRADE") == 0) {
        return do_upgrade(city, args, nargs);
    }
    if (strcmp(cmd, "DEMOLISH") == 0) {
        return do_demolish(city, args, nargs);
    }
    return do_step(city, args, nargs);
}

int main(void) {
    City city;
    History hist;
    int has_city = 0;
    char buffer[8192];
    memset(&city, 0, sizeof(City));
    memset(&hist, 0, sizeof(History));
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *tokens[8];
        int argc = 0;
        char *tok = strtok(buffer, " \t\r\n");
        while (tok != NULL && argc < 8) {
            tokens[argc] = tok;
            argc = argc + 1;
            tok = strtok(NULL, " \t\r\n");
        }
        if (argc == 0) {
            continue;
        }
        if (!is_known(tokens[0])) {
            printf("ERR CMD\n");
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            City fresh;
            memset(&fresh, 0, sizeof(City));
            if (do_init(tokens + 1, argc - 1, &fresh)) {
                if (has_city) {
                    city_free(&city);
                }
                city = fresh;
                has_city = 1;
                history_clear(&hist);
            }
            continue;
        }
        if (!has_city) {
            printf("ERR STATE\n");
            continue;
        }
        if (is_mutating(tokens[0])) {
            int ok = 0;
            history_record(&hist, &city);
            ok = run_mutation(&city, tokens[0], tokens + 1, argc - 1);
            if (!ok) {
                history_rollback(&hist, &city);
            }
            continue;
        }
        if (strcmp(tokens[0], "UNDO") == 0) {
            if (!history_rollback(&hist, &city)) {
                printf("ERR UNDO\n");
            } else {
                printf("OK UNDO %d %d\n", city.tick, city.count);
            }
            continue;
        }
        if (strcmp(tokens[0], "QUERY") == 0) {
            do_query(&city, tokens + 1, argc - 1);
            continue;
        }
        if (strcmp(tokens[0], "LIST") == 0) {
            do_list(&city, tokens + 1, argc - 1);
            continue;
        }
        if (strcmp(tokens[0], "RANK") == 0) {
            do_rank(&city, tokens + 1, argc - 1);
            continue;
        }
        do_stats(&city);
    }
    history_clear(&hist);
    if (has_city) {
        city_free(&city);
    }
    return 0;
}
