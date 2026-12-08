#include "common.h"

static bool checkpoint(Engine *engine, char error[ERROR_SIZE]) {
    Snapshot before;
    if (!reg_snapshot(&engine->repo, &before)) {
        strcpy(error, "SYNTAX");
        return false;
    }
    if (!jrn_push(&engine->journal, before)) {
        snapshot_free(&before);
        strcpy(error, "SYNTAX");
        return false;
    }
    return true;
}

void ops_init(Engine *engine) {
    reg_init(&engine->repo);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->repo);
    jrn_free(&engine->journal);
}

bool ops_register(Engine *engine, const ParsedLine *line,
                  char error[ERROR_SIZE], char output[160]) {
    const char *required[] = {"id", "name", "prio", "dur", "deadline"};
    const char *id = NULL;
    const char *name = NULL;
    int64_t prio;
    int64_t dur;
    int64_t deadline;
    size_t length;
    Task task;
    if (!lex_require(line, required, 5, NULL, 0, error)) {
        return false;
    }
    if (!lex_id(lex_get(line, "id"), &length, error) ||
        !lex_id(lex_get(line, "name"), &length, error)) {
        return false;
    }
    id = lex_get(line, "id");
    name = lex_get(line, "name");
    if (!lex_int(lex_get(line, "prio"), &prio, error) ||
        !lex_int(lex_get(line, "dur"), &dur, error) ||
        !lex_int(lex_get(line, "deadline"), &deadline, error)) {
        return false;
    }
    if (!dom_valid_values(name, prio, dur, deadline)) {
        strcpy(error, "RANGE");
        return false;
    }
    if (reg_contains(&engine->repo, id)) {
        strcpy(error, "DUPLICATE");
        return false;
    }
    if (!checkpoint(engine, error)) {
        return false;
    }
    task = dom_task_make(id, name, prio, dur, deadline);
    if (!reg_add(&engine->repo, &task)) {
        strcpy(error, "SYNTAX");
        return false;
    }
    snprintf(output, 160, "OK REGISTER %s", id);
    return true;
}

bool ops_update(Engine *engine, const ParsedLine *line,
                char error[ERROR_SIZE], char output[160]) {
    const char *required[] = {"id", "field", "value"};
    const char *id;
    const char *field;
    const char *text;
    size_t length;
    int64_t number = 0;
    Task candidate;
    Task *current;
    if (!lex_require(line, required, 3, NULL, 0, error)) {
        return false;
    }
    if (!lex_id(lex_get(line, "id"), &length, error)) {
        return false;
    }
    id = lex_get(line, "id");
    field = lex_get(line, "field");
    if (strcmp(field, "name") != 0 && strcmp(field, "prio") != 0 &&
        strcmp(field, "dur") != 0 && strcmp(field, "deadline") != 0) {
        strcpy(error, "SYNTAX");
        return false;
    }
    current = reg_get(&engine->repo, id);
    if (current == NULL) {
        strcpy(error, "NOT_FOUND");
        return false;
    }
    text = lex_get(line, "value");
    if (strcmp(field, "name") == 0) {
        if (!lex_id(text, &length, error)) {
            return false;
        }
    } else if (!lex_int(text, &number, error)) {
        return false;
    }
    candidate = *current;
    if (strcmp(field, "name") == 0) {
        strncpy(candidate.name, text, MAX_ID);
        candidate.name[MAX_ID] = '\0';
    } else if (strcmp(field, "prio") == 0) {
        candidate.prio = number;
    } else if (strcmp(field, "dur") == 0) {
        candidate.dur = number;
    } else {
        candidate.deadline = number;
    }
    if (!dom_valid_values(candidate.name, candidate.prio, candidate.dur,
                          candidate.deadline)) {
        strcpy(error, "RANGE");
        return false;
    }
    if (dom_scheduled(&candidate)) {
        bool blocked = !dom_fits_window(candidate.start, candidate.dur,
                                        engine->repo.window_begin,
                                        engine->repo.window_end) ||
                       dom_end(&candidate) > candidate.deadline ||
                       dom_conflicts(&engine->repo, candidate.start, candidate.dur,
                                     candidate.id);
        if (blocked) {
            strcpy(error, "CONFLICT");
            return false;
        }
    }
    if (!checkpoint(engine, error)) {
        return false;
    }
    reg_replace(&engine->repo, &candidate);
    if (strcmp(field, "name") == 0) {
        snprintf(output, 160, "OK UPDATE %s %s=%s", id, field, text);
    } else {
        snprintf(output, 160, "OK UPDATE %s %s=%" PRId64, id, field, number);
    }
    return true;
}

bool ops_remove(Engine *engine, const ParsedLine *line,
                char error[ERROR_SIZE], char output[160]) {
    const char *required[] = {"id"};
    const char *id;
    size_t length;
    if (!lex_require(line, required, 1, NULL, 0, error)) {
        return false;
    }
    if (!lex_id(lex_get(line, "id"), &length, error)) {
        return false;
    }
    id = lex_get(line, "id");
    if (!reg_contains(&engine->repo, id)) {
        strcpy(error, "NOT_FOUND");
        return false;
    }
    if (!checkpoint(engine, error)) {
        return false;
    }
    reg_remove(&engine->repo, id);
    snprintf(output, 160, "OK REMOVE %s", id);
    return true;
}

bool ops_window(Engine *engine, const ParsedLine *line,
                char error[ERROR_SIZE], char output[160]) {
    const char *required[] = {"begin", "end"};
    int64_t begin;
    int64_t end;
    size_t index;
    if (!lex_require(line, required, 2, NULL, 0, error)) {
        return false;
    }
    if (!lex_int(lex_get(line, "begin"), &begin, error) ||
        !lex_int(lex_get(line, "end"), &end, error)) {
        return false;
    }
    if (!dom_valid_window(begin, end)) {
        strcpy(error, "RANGE");
        return false;
    }
    for (index = 0; index < reg_count(&engine->repo); index++) {
        const Task *task = reg_at(&engine->repo, index);
        if (dom_scheduled(task) &&
            !dom_fits_window(task->start, task->dur, begin, end)) {
            strcpy(error, "CONFLICT");
            return false;
        }
    }
    if (!checkpoint(engine, error)) {
        return false;
    }
    reg_set_window(&engine->repo, begin, end);
    snprintf(output, 160, "OK WINDOW %" PRId64 " %" PRId64, begin, end);
    return true;
}

bool ops_schedule(Engine *engine, const ParsedLine *line,
                  char error[ERROR_SIZE], char output[160]) {
    const char *required[] = {"id", "start"};
    const char *id;
    size_t length;
    int64_t start;
    Task *task;
    if (!lex_require(line, required, 2, NULL, 0, error)) {
        return false;
    }
    if (!lex_id(lex_get(line, "id"), &length, error)) {
        return false;
    }
    id = lex_get(line, "id");
    task = reg_get(&engine->repo, id);
    if (task == NULL) {
        strcpy(error, "NOT_FOUND");
        return false;
    }
    if (dom_scheduled(task)) {
        strcpy(error, "STATE");
        return false;
    }
    if (!lex_int(lex_get(line, "start"), &start, error)) {
        return false;
    }
    if (start < 0 || start > HORIZON_END) {
        strcpy(error, "RANGE");
        return false;
    }
    if (!dom_fits_window(start, task->dur, engine->repo.window_begin,
                         engine->repo.window_end) ||
        start + task->dur > task->deadline ||
        dom_conflicts(&engine->repo, start, task->dur, "")) {
        strcpy(error, "CONFLICT");
        return false;
    }
    if (!checkpoint(engine, error)) {
        return false;
    }
    task->start = start;
    snprintf(output, 160, "OK SCHEDULE %s %" PRId64 " %" PRId64, id, start,
             dom_end(task));
    return true;
}

bool ops_rollback(Engine *engine, const ParsedLine *line,
                  char error[ERROR_SIZE], char output[160]) {
    const char *optional[] = {"steps"};
    const char *text = lex_get(line, "steps");
    int64_t steps;
    size_t applied;
    Snapshot restored;
    if (!lex_require(line, NULL, 0, optional, 1, error)) {
        return false;
    }
    if (!lex_int(text == NULL ? "1" : text, &steps, error)) {
        return false;
    }
    if (steps < 1 || steps > 1000) {
        strcpy(error, "RANGE");
        return false;
    }
    if (!jrn_rollback(&engine->journal, (size_t)steps, &applied, &restored)) {
        strcpy(error, "EMPTY");
        return false;
    }
    reg_restore(&engine->repo, &restored);
    snprintf(output, 160, "OK ROLLBACK %zu", applied);
    return true;
}
