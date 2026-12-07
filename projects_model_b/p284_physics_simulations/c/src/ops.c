#include "common.h"

void eng_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->steps = 0;
    engine->time = 0;
}

static StatusCode eng_record(Engine *engine) {
    Body snapshot[MAX_BODIES];
    int count = reg_count(&engine->registry);
    reg_snapshot(&engine->registry, snapshot);
    return jrn_record(&engine->journal, snapshot, count, engine->steps, engine->time);
}

StatusCode eng_register(Engine *engine, const Body *body) {
    StatusCode status = reg_ensure_new(&engine->registry, body->ident);
    if (status != ST_OK) return status;
    status = eng_record(engine);
    if (status != ST_OK) return status;
    return reg_add(&engine->registry, body);
}

StatusCode eng_update(Engine *engine, const char *ident,
                      const i64 values[FIELD_COUNT], const bool flags[FIELD_COUNT],
                      Body *revised) {
    const Body *base = reg_find(&engine->registry, ident);
    if (base == NULL) return ST_NOT_FOUND;
    StatusCode status = dom_update(base, values, flags, revised);
    if (status != ST_OK) return status;
    status = eng_record(engine);
    if (status != ST_OK) return status;
    return reg_replace(&engine->registry, revised);
}

StatusCode eng_remove(Engine *engine, const char *ident) {
    const Body *base = reg_find(&engine->registry, ident);
    if (base == NULL) return ST_NOT_FOUND;
    StatusCode status = eng_record(engine);
    if (status != ST_OK) return status;
    Body removed;
    return reg_remove(&engine->registry, ident, &removed);
}

StatusCode eng_step(Engine *engine, i64 ticks, i64 gravity) {
    Body advanced[MAX_BODIES];
    int count = 0;
    for (int i = 0; i < engine->registry.count; i++) {
        const Body *body = &engine->registry.items[i];
        i64 next_v = body->v + gravity * ticks;
        i64 next_x = body->x + body->v * ticks + gravity * ticks * (ticks + 1) / 2;
        StatusCode status = dom_check_evolved(next_x, next_v);
        if (status != ST_OK) return status;
        advanced[count] = *body;
        advanced[count].x = next_x;
        advanced[count].v = next_v;
        count++;
    }
    StatusCode status = eng_record(engine);
    if (status != ST_OK) return status;
    for (int i = 0; i < count; i++) reg_replace(&engine->registry, &advanced[i]);
    engine->steps += 1;
    engine->time += ticks;
    return ST_OK;
}

StatusCode eng_rollback(Engine *engine, int count) {
    JournalEntry entry;
    StatusCode status = jrn_rewind(&engine->journal, count, &entry);
    if (status != ST_OK) return status;
    reg_restore(&engine->registry, entry.bodies, entry.count);
    engine->steps = entry.steps;
    engine->time = entry.time;
    jrn_free_entry(&entry);
    return ST_OK;
}
