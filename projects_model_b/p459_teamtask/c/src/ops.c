#include "common.h"

typedef struct {
    char key[16];
    char text[TOKEN_MAX];
    int64_t number;
} Change;

void res_add(Result *result, const char *line) {
    if (result->count < MAX_RESULT) {
        snprintf(result->lines[result->count], LINE_MAX_LEN, "%s", line);
        result->count++;
    }
}

void ops_init(OpEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

void ops_create(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result) {
    if (n != 5) { res_add(result, "ERR ARGS"); return; }
    if (!lex_identifier(args[0]) || !lex_identifier(args[1])) { res_add(result, "ERR NAME"); return; }
    int64_t priority, points, due;
    char error[8];
    if (!lex_bounded(args[2], 1, 5, &priority, error)) { snprintf(result->lines[result->count], LINE_MAX_LEN, "ERR %s", error); result->count++; return; }
    if (!lex_bounded(args[3], 0, 1000, &points, error)) { snprintf(result->lines[result->count], LINE_MAX_LEN, "ERR %s", error); result->count++; return; }
    if (!lex_bounded(args[4], 0, 365, &due, error)) { snprintf(result->lines[result->count], LINE_MAX_LEN, "ERR %s", error); result->count++; return; }
    if (reg_exists(engine->registry, args[0])) { res_add(result, "ERR EXISTS"); return; }
    Snapshot saved;
    if (!reg_snapshot(engine->registry, &saved)) { res_add(result, "ERR MEMORY"); return; }
    Task task = dom_build_task(args[0], args[1], priority, points, due);
    reg_insert(engine->registry, &task);
    jrn_record(engine->journal, &saved);
    snap_free(&saved);
    snprintf(result->lines[result->count], LINE_MAX_LEN, "OK CREATE %s", args[0]);
    result->count++;
}

void ops_update(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result) {
    if (n < 2) { res_add(result, "ERR ARGS"); return; }
    if (!lex_identifier(args[0])) { res_add(result, "ERR NAME"); return; }
    Task *task = reg_fetch(engine->registry, args[0]);
    if (task == NULL) { res_add(result, "ERR NOTFOUND"); return; }
    Change changes[MAX_TOKENS];
    int count = 0;
    for (int index = 1; index < n; index++) {
        char key[16], value[TOKEN_MAX];
        if (!lex_assignment(args[index], key, value)) { res_add(result, "ERR ARGS"); return; }
        if (!(strcmp(key, "owner") == 0 || strcmp(key, "priority") == 0 ||
              strcmp(key, "points") == 0 || strcmp(key, "due") == 0 || strcmp(key, "status") == 0)) {
            res_add(result, "ERR ARGS"); return;
        }
        for (int old = 0; old < count; old++) {
            if (strcmp(changes[old].key, key) == 0) { res_add(result, "ERR ARGS"); return; }
        }
        Change change;
        memset(&change, 0, sizeof(change));
        strcpy(change.key, key);
        strcpy(change.text, value);
        if (strcmp(key, "owner") == 0) {
            if (!lex_identifier(value)) { res_add(result, "ERR NAME"); return; }
        } else if (strcmp(key, "status") == 0) {
            if (!dom_valid_status(value)) { res_add(result, "ERR STATUS"); return; }
            if (!dom_valid_transition(task->status, value)) { res_add(result, "ERR STATE"); return; }
        } else {
            int64_t low = strcmp(key, "priority") == 0 ? 1 : 0;
            int64_t high = strcmp(key, "priority") == 0 ? 5 : (strcmp(key, "points") == 0 ? 1000 : 365);
            char error[8];
            if (!lex_bounded(value, low, high, &change.number, error)) {
                snprintf(result->lines[result->count], LINE_MAX_LEN, "ERR %s", error);
                result->count++;
                return;
            }
        }
        changes[count++] = change;
    }
    Snapshot saved;
    if (!reg_snapshot(engine->registry, &saved)) { res_add(result, "ERR MEMORY"); return; }
    for (int index = 0; index < count; index++) {
        if (strcmp(changes[index].key, "owner") == 0) strcpy(task->owner, changes[index].text);
        else if (strcmp(changes[index].key, "status") == 0) strcpy(task->status, changes[index].text);
        else if (strcmp(changes[index].key, "priority") == 0) task->priority = changes[index].number;
        else if (strcmp(changes[index].key, "points") == 0) task->points = changes[index].number;
        else task->due = changes[index].number;
    }
    jrn_record(engine->journal, &saved);
    snap_free(&saved);
    snprintf(result->lines[result->count], LINE_MAX_LEN, "OK UPDATE %s", args[0]);
    result->count++;
}

void ops_remove(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result) {
    if (n != 1) { res_add(result, "ERR ARGS"); return; }
    if (!lex_identifier(args[0])) { res_add(result, "ERR NAME"); return; }
    if (!reg_exists(engine->registry, args[0])) { res_add(result, "ERR NOTFOUND"); return; }
    Snapshot saved;
    if (!reg_snapshot(engine->registry, &saved)) { res_add(result, "ERR MEMORY"); return; }
    reg_remove(engine->registry, args[0]);
    jrn_record(engine->journal, &saved);
    snap_free(&saved);
    snprintf(result->lines[result->count], LINE_MAX_LEN, "OK REMOVE %s", args[0]);
    result->count++;
}

void ops_rollback(OpEngine *engine, char args[][TOKEN_MAX], int n, Result *result) {
    if (n != 1) { res_add(result, "ERR ARGS"); return; }
    int64_t count;
    char error[8];
    if (!lex_bounded(args[0], 1, 50, &count, error)) {
        snprintf(result->lines[result->count], LINE_MAX_LEN, "ERR %s", error);
        result->count++;
        return;
    }
    if (jrn_empty(engine->journal)) { res_add(result, "ERR EMPTY"); return; }
    Snapshot target;
    int64_t actual = 0;
    jrn_rewind(engine->journal, count, &actual, &target);
    reg_restore(engine->registry, &target);
    snap_free(&target);
    snprintf(result->lines[result->count], LINE_MAX_LEN, "OK ROLLBACK %" PRId64, actual);
    result->count++;
}
