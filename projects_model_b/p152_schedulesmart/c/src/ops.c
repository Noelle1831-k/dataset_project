#include "common.h"

static const char *const REGISTER_KEYS[] = {
    "id", "name", "duration", "priority", "deadline"
};
static const char *const UPDATE_KEYS[] = {
    "id", "name", "duration", "priority", "deadline"
};

static StatusCode emit_error(Lines *lines, const char *code)
{
    lines_add(lines, code);
    return ST_BAD_ARG;
}

void ops_init(Engine *engine)
{
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine)
{
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

StatusCode ops_register(Engine *engine, const Args *args, Lines *lines)
{
    int64_t duration;
    int64_t priority;
    int64_t deadline;
    const char *id;
    const char *name;
    Task task;
    char output[96];

    if (!only_keys(args, REGISTER_KEYS, 5) || args->count != 5) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    id = args_get(args, "id");
    name = args_get(args, "name");
    if (id == NULL || name == NULL ||
        !decode_int(args, "duration", true, 0, 1, 100000, &duration) ||
        !decode_int(args, "priority", true, 0, 0, 100, &priority) ||
        !decode_int(args, "deadline", true, 0, 0, 1000000, &deadline) ||
        !dom_make_task(id, name, duration, priority, deadline, &task)) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    if (!reg_add(&engine->registry, &task)) {
        return emit_error(lines, "ERR EXISTS");
    }
    if (!jrn_record(&engine->journal, engine->registry.items, engine->registry.count)) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    snprintf(output, sizeof(output), "OK REGISTER id=%s", task.id);
    lines_add(lines, output);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Args *args, Lines *lines)
{
    Task *found;
    Task revised;
    Task validated;
    const char *id;
    char output[96];
    const char *numeric[] = {"duration", "priority", "deadline"};
    const int64_t lows[] = {1, 0, 0};
    const int64_t highs[] = {100000, 100, 1000000};
    int index;

    if (!only_keys(args, UPDATE_KEYS, 5) || args->count < 2) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    id = args_get(args, "id");
    if (id == NULL) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    found = reg_get(&engine->registry, id);
    if (found == NULL) {
        return emit_error(lines, "ERR NOT_FOUND");
    }
    revised = *found;
    if (args_get(args, "name") != NULL) {
        const char *new_name = args_get(args, "name");
        if (!dom_name_ok(new_name)) {
            return emit_error(lines, "ERR BAD_ARG");
        }
        strcpy(revised.name, new_name);
    }
    for (index = 0; index < 3; ++index) {
        const char *text = args_get(args, numeric[index]);
        if (text != NULL) {
            int64_t value;
            if (!parse_nonneg(text, lows[index], highs[index], &value)) {
                return emit_error(lines, "ERR BAD_ARG");
            }
            if (index == 0) {
                revised.duration = value;
            } else if (index == 1) {
                revised.priority = value;
            } else {
                revised.deadline = value;
            }
        }
    }
    if (!dom_make_task(revised.id, revised.name, revised.duration,
                       revised.priority, revised.deadline, &validated)) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    reg_replace(&engine->registry, &validated);
    if (!jrn_record(&engine->journal, engine->registry.items, engine->registry.count)) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    snprintf(output, sizeof(output), "OK UPDATE id=%s", validated.id);
    lines_add(lines, output);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Args *args, Lines *lines)
{
    const char *id;
    char output[96];
    if (!only_keys(args, (const char *const[]){ "id" }, 1) || args->count != 1) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    id = args_get(args, "id");
    if (id == NULL || !reg_remove(&engine->registry, id)) {
        return emit_error(lines, "ERR NOT_FOUND");
    }
    if (!jrn_record(&engine->journal, engine->registry.items, engine->registry.count)) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    snprintf(output, sizeof(output), "OK REMOVE id=%s", id);
    lines_add(lines, output);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Args *args, Lines *lines)
{
    int64_t steps;
    Task *restored = NULL;
    int count = 0;
    char output[96];

    if (!only_keys(args, (const char *const[]){ "steps" }, 1) || args->count != 1) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    if (!decode_int(args, "steps", true, 0, 1, 100000, &steps)) {
        return emit_error(lines, "ERR BAD_ARG");
    }
    if (!jrn_rollback(&engine->journal, steps, &restored, &count)) {
        return emit_error(lines, "ERR EMPTY");
    }
    if (!reg_restore(&engine->registry, restored, count)) {
        free(restored);
        return emit_error(lines, "ERR BAD_ARG");
    }
    free(restored);
    snprintf(output, sizeof(output), "OK ROLLBACK steps=%" PRId64 " restored=%d",
             steps, engine->registry.count);
    lines_add(lines, output);
    return ST_OK;
}
