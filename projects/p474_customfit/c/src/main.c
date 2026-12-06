#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void run_profile(Store *store, char **args, int argc) {
    Profile spec;
    memset(&spec, 0, sizeof(spec));
    const char *error = "";
    if (!parser_profile(args, argc, &spec, &error)) {
        print_error(error);
        return;
    }
    mutations_save_profile(store, &spec);
    printf("OK PROFILE %s\n", spec.uid);
}

static void run_add(Store *store, char **args, int argc) {
    Exercise spec;
    memset(&spec, 0, sizeof(spec));
    const char *error = "";
    if (!parser_add(args, argc, &spec, &error)) {
        print_error(error);
        return;
    }
    if (!mutations_add_exercise(store, &spec, &error)) {
        print_error(error);
        return;
    }
    printf("OK ADD %s\n", spec.eid);
}

static void run_plan(Store *store, char **args, int argc) {
    if (argc != 1) {
        print_error("ARG_COUNT");
        return;
    }
    if (!parser_valid_id(args[0])) {
        print_error("INVALID_ID");
        return;
    }
    const char *error = "";
    Profile *profile = store_require_profile(store, args[0], &error);
    if (profile == NULL) {
        print_error(error);
        return;
    }
    Plan plan;
    ranking_plan(store, profile, &plan);
    printf("PLAN %s %d %d %d\n", args[0], plan.count, plan.total, plan.rest_days);
    int index = 0;
    while (index < plan.count) {
        printf("ITEM %s %d\n", plan.items[index].eid, plan.items[index].duration);
        index += 1;
    }
    printf("END\n");
}

static void run_log(Store *store, char **args, int argc) {
    Log spec;
    memset(&spec, 0, sizeof(spec));
    const char *error = "";
    if (!parser_log(args, argc, &spec, &error)) {
        print_error(error);
        return;
    }
    Log saved;
    memset(&saved, 0, sizeof(saved));
    if (!mutations_log_session(store, &spec, &saved, &error)) {
        print_error(error);
        return;
    }
    printf("OK LOG %s %s %d\n", saved.uid, saved.eid, saved.day);
}

static void run_undo(Store *store, char **args, int argc) {
    (void)args;
    if (argc != 0) {
        print_error("ARG_COUNT");
        return;
    }
    const char *kind = "";
    const char *error = "";
    if (!history_undo_last(store, &kind, &error)) {
        print_error(error);
        return;
    }
    printf("OK UNDO %s\n", kind);
}

static void run_list(Store *store, char **args, int argc) {
    ListQuery spec;
    memset(&spec, 0, sizeof(spec));
    const char *error = "";
    if (!parser_list(args, argc, &spec, &error)) {
        print_error(error);
        return;
    }
    Profile *profile = store_require_profile(store, spec.uid, &error);
    if (profile == NULL) {
        print_error(error);
        return;
    }
    Log items[MAX_LOGS];
    int total = 0;
    int count = query_list(store, profile->uid, spec.category, items, MAX_LOGS, &total);
    printf("LIST %s %d %d\n", spec.uid, count, total);
    int index = 0;
    while (index < count) {
        printf("ITEM %d %s %d\n", items[index].day, items[index].eid, items[index].minutes);
        index += 1;
    }
    printf("END\n");
}

static void run_stats(Store *store, char **args, int argc) {
    if (argc != 1) {
        print_error("ARG_COUNT");
        return;
    }
    if (!parser_valid_id(args[0])) {
        print_error("INVALID_ID");
        return;
    }
    const char *error = "";
    Profile *profile = store_require_profile(store, args[0], &error);
    if (profile == NULL) {
        print_error(error);
        return;
    }
    Stats stats;
    analytics_compute(store, profile->uid, &stats);
    printf("STATS %s %d %d %d %d %d\n", stats.uid, stats.sessions, stats.total,
           stats.average, stats.streak, stats.active_days);
    printf("CAT %d %d %d\n", stats.cat_strength, stats.cat_cardio, stats.cat_mobility);
    printf("FAV %s %d\n", stats.favorite_eid, stats.favorite_minutes);
    printf("END\n");
}

static void dispatch(Store *store, const char *command, char **args, int argc) {
    if (strcmp(command, "PROFILE") == 0) {
        run_profile(store, args, argc);
    } else if (strcmp(command, "ADD") == 0) {
        run_add(store, args, argc);
    } else if (strcmp(command, "PLAN") == 0) {
        run_plan(store, args, argc);
    } else if (strcmp(command, "LOG") == 0) {
        run_log(store, args, argc);
    } else if (strcmp(command, "UNDO") == 0) {
        run_undo(store, args, argc);
    } else if (strcmp(command, "LIST") == 0) {
        run_list(store, args, argc);
    } else if (strcmp(command, "STATS") == 0) {
        run_stats(store, args, argc);
    } else {
        print_error("UNKNOWN_COMMAND");
    }
}

int main(void) {
    Store store;
    store_init(&store);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = parser_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            print_error("ARG_COUNT");
            continue;
        }
        dispatch(&store, command, &tokens[1], count - 1);
    }
    return 0;
}
