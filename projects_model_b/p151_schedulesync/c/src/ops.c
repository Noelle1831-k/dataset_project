#include "common.h"

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    memset(&engine->journal, 0, sizeof(Journal));
}

static void print_mutation(const char *verb, const char *id, Engine *engine) {
    printf("OK %s id=%s rev=%" PRId64 " count=%d\n", verb, id,
           engine->registry.revision, reg_count(&engine->registry));
}

static void handle_register(Engine *engine, const Pairs *pairs) {
    Task task;
    StatusCode code = dom_build_task(pairs, &task);
    if (code != ST_OK) {
        printf("ERR %s\n", dom_error_name(code));
        return;
    }
    if (reg_find(&engine->registry, task.id) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (reg_conflict(&engine->registry, &task, "") != NULL) {
        printf("ERR CONFLICT\n");
        return;
    }
    if (!jrn_capture(&engine->journal, &engine->registry)) {
        printf("ERR INTERNAL\n");
        return;
    }
    reg_add(&engine->registry, &task);
    print_mutation("REGISTER", task.id, engine);
}

static void handle_update(Engine *engine, const Pairs *pairs) {
    const char *id = lex_pair_get(pairs, "id");
    if (id == NULL || !lex_valid_token(id, MAX_ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    Pairs changes;
    memset(&changes, 0, sizeof(Pairs));
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, "id") != 0) {
            changes.items[changes.count] = pairs->items[index];
            changes.count++;
        }
    }
    Task *current = reg_find(&engine->registry, id);
    if (current == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Task changed;
    StatusCode code = dom_update_task(current, &changes, &changed);
    if (code != ST_OK) {
        printf("ERR %s\n", dom_error_name(code));
        return;
    }
    if (reg_conflict(&engine->registry, &changed, id) != NULL) {
        printf("ERR CONFLICT\n");
        return;
    }
    if (!jrn_capture(&engine->journal, &engine->registry)) {
        printf("ERR INTERNAL\n");
        return;
    }
    reg_replace(&engine->registry, &changed);
    print_mutation("UPDATE", changed.id, engine);
}

static void handle_remove(Engine *engine, const Pairs *pairs) {
    if (pairs->count != 1 || !lex_pair_has(pairs, "id")) {
        printf("ERR ARG\n");
        return;
    }
    const char *id = lex_pair_get(pairs, "id");
    if (!lex_valid_token(id, MAX_ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    if (reg_find(&engine->registry, id) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!jrn_capture(&engine->journal, &engine->registry)) {
        printf("ERR INTERNAL\n");
        return;
    }
    reg_remove(&engine->registry, id);
    print_mutation("REMOVE", id, engine);
}

static void handle_rollback(Engine *engine, const Pairs *pairs) {
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, "steps") != 0) {
            printf("ERR ARG\n");
            return;
        }
    }
    int64_t steps = 1;
    const char *text = lex_pair_get(pairs, "steps");
    if (text != NULL) {
        if (!lex_parse_uint(text, &steps)) {
            printf("ERR FORMAT\n");
            return;
        }
        if (steps < 1 || steps > 100000) {
            printf("ERR RANGE\n");
            return;
        }
    }
    if (!jrn_rollback(&engine->journal, &engine->registry, steps)) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK ROLLBACK steps=%" PRId64 " rev=%" PRId64 " count=%d\n",
           steps, engine->registry.revision, reg_count(&engine->registry));
}

void ops_handle(Engine *engine, const char *command, const Pairs *pairs) {
    if (strcmp(command, "REGISTER") == 0) {
        handle_register(engine, pairs);
    } else if (strcmp(command, "UPDATE") == 0) {
        handle_update(engine, pairs);
    } else if (strcmp(command, "REMOVE") == 0) {
        handle_remove(engine, pairs);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        handle_rollback(engine, pairs);
    } else if (strcmp(command, "FILTER") == 0) {
        Task all[MAX_TASKS];
        int count = reg_export_sorted(&engine->registry, all, MAX_TASKS);
        srch_run_filter(all, count, pairs);
    } else if (strcmp(command, "REPORT") == 0) {
        Task all[MAX_TASKS];
        int count = reg_export_sorted(&engine->registry, all, MAX_TASKS);
        met_run_report(all, count, pairs);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}
