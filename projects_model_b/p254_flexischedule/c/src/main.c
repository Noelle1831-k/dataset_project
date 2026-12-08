#include "common.h"

static bool is_metric(const char *text) {
    return strcmp(text, "priority") == 0 || strcmp(text, "duration") == 0 ||
           strcmp(text, "start") == 0 || strcmp(text, "slack") == 0;
}

static const char *decode_update(const Parsed *parsed, TaskPatch *patch, int *id) {
    const char *value;
    memset(patch, 0, sizeof(*patch));
    if (lex_pair(parsed, "id") == NULL) return "E_ARGS";
    if ((value = lex_pair(parsed, "title")) != NULL) {
        patch->has_title = true;
        if (!lex_parse_title(value, patch->title)) return "E_VALUE";
    }
    if ((value = lex_pair(parsed, "priority")) != NULL) {
        int64_t number;
        patch->has_priority = true;
        if (!lex_parse_int(value, 1, 5, &number)) return "E_VALUE";
        patch->priority = (int)number;
    }
    if ((value = lex_pair(parsed, "duration")) != NULL) {
        int64_t number;
        patch->has_duration = true;
        if (!lex_parse_int(value, 5, 480, &number) || number % 5 != 0) return "E_VALUE";
        patch->duration = (int)number;
    }
    if ((value = lex_pair(parsed, "window")) != NULL) {
        patch->has_window = true;
        if (!lex_parse_window(value, &patch->window_start, &patch->window_end)) return "E_VALUE";
    }
    if ((value = lex_pair(parsed, "category")) != NULL) {
        patch->has_category = true;
        if (!dom_is_category(value)) return "E_VALUE";
        strcpy(patch->category, value);
    }
    if ((value = lex_pair(parsed, "status")) != NULL) {
        patch->has_status = true;
        if (!dom_is_status(value)) return "E_VALUE";
        strcpy(patch->status, value);
    }
    if (!patch->has_title && !patch->has_priority && !patch->has_duration &&
        !patch->has_window && !patch->has_category && !patch->has_status) return "E_ARGS";
    int64_t number;
    if (!lex_parse_int(lex_pair(parsed, "id"), 1, 999999, &number)) return "E_VALUE";
    *id = (int)number;
    return NULL;
}

static const char *decode_filter(const Parsed *parsed, FilterSpec *spec) {
    const char *value;
    memset(spec, 0, sizeof(*spec));
    if ((value = lex_pair(parsed, "category")) != NULL) {
        if (!dom_is_category(value)) return "E_VALUE";
        spec->has_category = true;
        strcpy(spec->category, value);
    }
    if ((value = lex_pair(parsed, "status")) != NULL) {
        if (!dom_is_status(value)) return "E_VALUE";
        spec->has_status = true;
        strcpy(spec->status, value);
    }
    if ((value = lex_pair(parsed, "priority")) != NULL) {
        int64_t number;
        if (!lex_parse_int(value, 1, 5, &number)) return "E_VALUE";
        spec->has_priority = true;
        spec->priority = (int)number;
    }
    if ((value = lex_pair(parsed, "priority_min")) != NULL) {
        int64_t number;
        if (!lex_parse_int(value, 1, 5, &number)) return "E_VALUE";
        spec->has_priority_min = true;
        spec->priority_min = (int)number;
    }
    if ((value = lex_pair(parsed, "priority_max")) != NULL) {
        int64_t number;
        if (!lex_parse_int(value, 1, 5, &number)) return "E_VALUE";
        spec->has_priority_max = true;
        spec->priority_max = (int)number;
    }
    if ((value = lex_pair(parsed, "min_slack")) != NULL) {
        int64_t number;
        if (!lex_parse_int(value, 0, 1440, &number)) return "E_VALUE";
        spec->has_min_slack = true;
        spec->min_slack = (int)number;
    }
    if ((value = lex_pair(parsed, "window")) != NULL) {
        if (!lex_parse_window(value, &spec->window_start, &spec->window_end)) return "E_VALUE";
        spec->has_window = true;
    }
    return NULL;
}

static const char *build_task(const Parsed *parsed, Task *task) {
    const char *value;
    int64_t number;
    memset(task, 0, sizeof(*task));
    if (!lex_require(parsed, (const char *const[]){"id", "title", "priority", "duration",
                                                   "window", "category"}, 6)) return "E_ARGS";
    if (!lex_parse_int(lex_pair(parsed, "id"), 1, 999999, &number)) return "E_VALUE";
    task->id = (int)number;
    if (!lex_parse_title(lex_pair(parsed, "title"), task->title)) return "E_VALUE";
    if (!lex_parse_int(lex_pair(parsed, "priority"), 1, 5, &number)) return "E_VALUE";
    task->priority = (int)number;
    if (!lex_parse_int(lex_pair(parsed, "duration"), 5, 480, &number)) return "E_VALUE";
    task->duration = (int)number;
    if (!lex_parse_window(lex_pair(parsed, "window"), &task->window_start, &task->window_end))
        return "E_VALUE";
    value = lex_pair(parsed, "category");
    if (!dom_is_category(value)) return "E_VALUE";
    strcpy(task->category, value);
    value = lex_pair(parsed, "status");
    if (value == NULL) {
        strcpy(task->status, "ACTIVE");
    } else {
        if (!dom_is_status(value)) return "E_VALUE";
        strcpy(task->status, value);
    }
    if (dom_validate(task) != ST_OK || task->duration % 5 != 0) return "E_VALUE";
    return NULL;
}

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static bool dispatch(const Parsed *parsed, Registry *registry, Journal *journal) {
    const char *command = parsed->command;
    const char *error;
    Reply reply;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return true;
    if (strcmp(command, "REGISTER") == 0) {
        Task task;
        if ((error = build_task(parsed, &task)) != NULL) print_error(error);
        else {
            reply = ops_register(registry, journal, &task);
            printf("%s\n", reply.message);
        }
        return false;
    }
    if (strcmp(command, "UPDATE") == 0) {
        TaskPatch patch;
        int id = 0;
        if ((error = decode_update(parsed, &patch, &id)) != NULL) print_error(error);
        else {
            reply = ops_update(registry, journal, id, &patch);
            printf("%s\n", reply.message);
        }
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        int64_t id;
        if (lex_pair(parsed, "id") == NULL) print_error("E_ARGS");
        else if (!lex_parse_int(lex_pair(parsed, "id"), 1, 999999, &id)) print_error("E_VALUE");
        else {
            reply = ops_remove(registry, journal, (int)id);
            printf("%s\n", reply.message);
        }
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps;
        if (lex_pair(parsed, "steps") == NULL) print_error("E_ARGS");
        else if (!lex_parse_int(lex_pair(parsed, "steps"), 1, 1000000000, &steps))
            print_error("E_VALUE");
        else {
            jrn_rollback(journal, (int)steps, &reply);
            printf("%s\n", reply.message);
        }
        return false;
    }
    if (strcmp(command, "FILTER") == 0) {
        FilterSpec spec;
        Task found[REG_MAX_TASKS];
        int count = 0;
        if ((error = decode_filter(parsed, &spec)) != NULL) {
            print_error(error);
        } else if (spec.has_priority_min && spec.has_priority_max &&
                   spec.priority_min > spec.priority_max) {
            print_error("E_VALUE");
        } else {
            Task sorted[REG_MAX_TASKS];
            int total = 0;
            reg_sorted(registry, sorted, &total);
            srch_filter(sorted, total, &spec, found, &count);
            char line[MET_LINE];
            for (int i = 0; i < count; ++i) {
                met_render_task(&found[i], line, sizeof(line));
                printf("%s\n", line);
            }
            printf("COUNT n=%d\n", count);
        }
        return false;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        Task sorted[REG_MAX_TASKS];
        Task ranked[REG_MAX_TASKS];
        int total = 0, count = 0;
        const char *metric = lex_pair(parsed, "metric");
        const char *k = lex_pair(parsed, "k");
        const char *category = lex_pair(parsed, "category");
        const char *status = lex_pair(parsed, "status");
        int64_t number;
        if (metric == NULL || !is_metric(metric)) print_error(metric == NULL ? "E_ARGS" : "E_VALUE");
        else if (k != NULL && !lex_parse_int(k, 1, 10, &number)) print_error("E_VALUE");
        else if (category != NULL && !dom_is_category(category)) print_error("E_VALUE");
        else if (status != NULL && !dom_is_status(status)) print_error("E_VALUE");
        else {
            int rank_count = k == NULL ? 5 : (int)number;
            reg_sorted(registry, sorted, &total);
            srch_leaderboard(sorted, total, metric, rank_count, category, status, ranked, &count);
            char line[MET_LINE];
            for (int i = 0; i < count; ++i) {
                met_render_rank(i + 1, &ranked[i], metric,
                                srch_metric_value(&ranked[i], metric), line, sizeof(line));
                printf("%s\n", line);
            }
            printf("COUNT n=%d\n", count);
        }
        return false;
    }
    if (strcmp(command, "REPORT") == 0) {
        Task sorted[REG_MAX_TASKS];
        int total = 0;
        char line[MET_REPORT];
        reg_sorted(registry, sorted, &total);
        met_report(sorted, total, line, sizeof(line));
        printf("%s\n", line);
        return false;
    }
    print_error("E_SYNTAX");
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[1024];
    reg_init(&registry);
    jrn_init(&journal, &registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        lex_tokenize(line, &parsed);
        if (parsed.blank) continue;
        if (parsed.error[0] != '\0') {
            print_error(parsed.error);
            continue;
        }
        if (dispatch(&parsed, &registry, &journal)) break;
    }
    jrn_free(&journal);
    return 0;
}
