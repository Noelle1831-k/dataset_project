#include "common.h"

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_register(Engine *engine, const char *id, const char *name, int64_t severity,
                  int64_t duration) {
    if (reg_contains(&engine->registry, id)) {
        printf("ERR CONFLICT\n");
        return;
    }
    if (!jrn_has_capacity(&engine->journal)) {
        printf("ERR RANGE\n");
        return;
    }
    Condition record;
    if (!dom_build(id, name, severity, duration, &record)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!reg_insert(&engine->registry, &record)) {
        printf("ERR CONFLICT\n");
        return;
    }
    if (!jrn_record(&engine->journal, "REGISTER", id, NULL)) {
        reg_remove(&engine->registry, id);
        printf("ERR RANGE\n");
        return;
    }
    printf("OK REGISTERED id=%s severity=%" PRId64 " duration=%" PRId64 " band=%s\n",
           record.id, record.severity, record.duration, dom_band(record.severity));
    if (record.severity >= 7) {
        printf("ALERT id=%s band=HIGH severity=%" PRId64 "\n", record.id, record.severity);
    }
}

void ops_update(Engine *engine, const char *id, int64_t severity, int64_t duration) {
    Condition *current = reg_find(&engine->registry, id);
    if (current == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!jrn_has_capacity(&engine->journal)) {
        printf("ERR RANGE\n");
        return;
    }
    Condition updated;
    dom_clone(current, &updated);
    updated.severity = severity;
    updated.duration = duration;
    updated.updates += 1;
    jrn_record(&engine->journal, "UPDATE", id, current);
    reg_replace(&engine->registry, &updated);
    printf("OK UPDATED id=%s severity=%" PRId64 " duration=%" PRId64 " band=%s\n",
           updated.id, updated.severity, updated.duration, dom_band(updated.severity));
    if (updated.severity >= 7) {
        printf("ALERT id=%s band=HIGH severity=%" PRId64 "\n", updated.id, updated.severity);
    }
}

void ops_log(Engine *engine, const char *id, const char *symptom, int64_t severity,
             int64_t minutes) {
    Condition *current = reg_find(&engine->registry, id);
    if (current == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (current->symptom_count >= MAX_SYMPTOMS) {
        printf("ERR RANGE\n");
        return;
    }
    if (!jrn_has_capacity(&engine->journal)) {
        printf("ERR RANGE\n");
        return;
    }
    Condition updated;
    dom_clone(current, &updated);
    dom_add_symptom(&updated, symptom, severity, minutes);
    jrn_record(&engine->journal, "LOG", id, current);
    reg_replace(&engine->registry, &updated);
    printf("OK LOGGED id=%s symptom=%s logs=%d\n", id, symptom, updated.symptom_count);
}

void ops_remove(Engine *engine, const char *id) {
    Condition *current = reg_find(&engine->registry, id);
    if (current == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!jrn_has_capacity(&engine->journal)) {
        printf("ERR RANGE\n");
        return;
    }
    jrn_record(&engine->journal, "REMOVE", id, current);
    reg_remove(&engine->registry, id);
    printf("OK REMOVED id=%s\n", id);
}

void ops_rollback(Engine *engine, int steps) {
    StatusCode status = jrn_rewind(&engine->journal, &engine->registry, steps);
    if (status == ST_BAD_ARG) {
        printf("ERR ARG\n");
        return;
    }
    if (status == ST_EMPTY) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK ROLLBACK steps=%d remaining=%d active=%d\n", steps,
           jrn_count(&engine->journal), reg_count(&engine->registry));
}
