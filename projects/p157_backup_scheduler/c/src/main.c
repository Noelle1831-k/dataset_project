#include "app.h"

typedef struct {
    Store store;
    History history;
} Engine;

static int run_mutation(Store *store, History *history, MutationFn fn,
                        char **args, int argc, char *err) {
    history_record(history, store);
    if (!fn(store, args, argc, err)) {
        if (!history_undo(history, store)) {
            strcpy(err, "ERR SYNTAX");
        }
        return 0;
    }
    return 1;
}

static Job **allocate_jobs(int count) {
    int slots = count > 0 ? count : 1;
    return (Job **)malloc((size_t)slots * sizeof(Job *));
}

static void handle_query(Engine *engine, char **args, int argc) {
    char mode[16];
    char err[32];
    Job **jobs;
    int count = 0;
    if (argc == 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    upper_copy(args[0], mode, sizeof(mode));
    if (strcmp(mode, "STATS") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        Stats stats = compute_stats(&engine->store);
        stats_print(&stats);
        return;
    }
    jobs = allocate_jobs(engine->store.count);
    if (jobs == NULL) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(mode, "RANK") == 0) {
        if (argc != 2) {
            printf("ERR SYNTAX\n");
        } else if (rank_jobs(&engine->store, args[1], jobs,
                             engine->store.count, &count, err)) {
            ranking_print(jobs, count);
        } else {
            printf("%s\n", err);
        }
    } else if (query_filter(&engine->store, args, argc, jobs,
                            engine->store.count, &count, err)) {
        query_print(jobs, count);
    } else {
        printf("%s\n", err);
    }
    free(jobs);
}

static void handle_plan(Engine *engine, char **args, int argc) {
    int day;
    int capacity;
    int used = 0;
    int run_count;
    char err[32];
    Job **runs;
    if (argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int_token(args[0], 0, 100000, &day, err)) {
        printf("%s\n", err);
        return;
    }
    if (!parse_int_token(args[1], 0, 10000000, &capacity, err)) {
        printf("%s\n", err);
        return;
    }
    runs = allocate_jobs(engine->store.count);
    if (runs == NULL) {
        printf("ERR SYNTAX\n");
        return;
    }
    history_record(&engine->history, &engine->store);
    run_count = plan_jobs(&engine->store, day, capacity, &used,
                          runs, engine->store.count);
    printf("PLAN %d %d %d\n", run_count, used, capacity - used);
    for (int i = 0; i < run_count; i += 1) {
        printf("RUN %d %s %d\n", runs[i]->id, runs[i]->name, runs[i]->size);
    }
    free(runs);
}

static int handle_command(Engine *engine, char *cmd, char **args, int argc) {
    int id;
    char err[32];
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "ADD") == 0) {
        if (argc != 6) {
            printf("ERR SYNTAX\n");
        } else if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
            printf("%s\n", err);
        } else if (run_mutation(&engine->store, &engine->history,
                                add_job, args, argc, err)) {
            printf("ADDED %d\n", id);
        } else {
            printf("%s\n", err);
        }
        return 0;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        if (argc != 3) {
            printf("ERR SYNTAX\n");
        } else if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
            printf("%s\n", err);
        } else if (run_mutation(&engine->store, &engine->history,
                                update_job, args, argc, err)) {
            printf("UPDATED %d\n", id);
        } else {
            printf("%s\n", err);
        }
        return 0;
    }
    if (strcmp(cmd, "DELETE") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
        } else if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
            printf("%s\n", err);
        } else if (run_mutation(&engine->store, &engine->history,
                                delete_job, args, argc, err)) {
            printf("DELETED %d\n", id);
        } else {
            printf("%s\n", err);
        }
        return 0;
    }
    if (strcmp(cmd, "TOGGLE") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
        } else if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
            printf("%s\n", err);
        } else if (run_mutation(&engine->store, &engine->history,
                                toggle_job, args, argc, err)) {
            Job *job = store_find(&engine->store, id);
            printf("TOGGLED %d %d\n", id, job->enabled);
        } else {
            printf("%s\n", err);
        }
        return 0;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
        } else if (history_undo(&engine->history, &engine->store)) {
            printf("UNDO OK\n");
        } else {
            printf("ERR NO_HISTORY\n");
        }
        return 0;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        handle_query(engine, args, argc);
        return 0;
    }
    if (strcmp(cmd, "PLAN") == 0) {
        handle_plan(engine, args, argc);
        return 0;
    }
    printf("ERR SYNTAX\n");
    return 0;
}

int main(void) {
    Engine engine;
    char line[1024];
    char cmd[32];
    char *args[16];
    int argc = 0;
    store_init(&engine.store);
    history_init(&engine.history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!parse_line(line, cmd, sizeof(cmd), args, &argc)) {
            continue;
        }
        if (handle_command(&engine, cmd, args, argc)) {
            break;
        }
    }
    history_free(&engine.history);
    store_free(&engine.store);
    return 0;
}
