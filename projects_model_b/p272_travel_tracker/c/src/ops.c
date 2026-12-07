#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode ops_add(OperationEngine *engine, const Command *command, char *message, size_t cap) {
    Trip trip;
    StatusCode status = dom_build_trip(command->fields, command->count, &trip);
    if (status != ST_OK) return status;
    status = reg_add(engine->registry, &trip);
    if (status != ST_OK) return status;
    jrn_record_add(engine->journal, &trip);
    snprintf(message, cap, "OK ADD id=%s", trip.id);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Command *command, char *message, size_t cap) {
    const Field *id_field = lex_find(command->fields, command->count, "id");
    char id[TRIP_ID_MAX + 1];
    Field changes[MAX_FIELDS];
    int change_count = 0;
    int i;
    const Trip *current;
    Trip updated;
    StatusCode status;
    if (id_field == NULL) return ST_MISSING_ARG;
    status = (StatusCode)lex_parse_word(id_field->value, TRIP_ID_MAX, id);
    if (status != ST_OK) return status;
    current = reg_get_const(engine->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    for (i = 0; i < command->count; i++) {
        if (strcmp(command->fields[i].key, "id") != 0) changes[change_count++] = command->fields[i];
    }
    status = dom_apply_changes(current, changes, change_count, &updated);
    if (status != ST_OK) return status;
    jrn_record_update(engine->journal, current);
    reg_replace(engine->registry, &updated);
    snprintf(message, cap, "OK UPDATE id=%s changed=%d", id, change_count);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Command *command, char *message, size_t cap) {
    const Field *id_field = lex_find(command->fields, command->count, "id");
    char id[TRIP_ID_MAX + 1];
    const Trip *current;
    StatusCode status;
    if (id_field == NULL) return ST_MISSING_ARG;
    if (command->count != 1) return ST_BAD_ARG;
    status = (StatusCode)lex_parse_word(id_field->value, TRIP_ID_MAX, id);
    if (status != ST_OK) return status;
    current = reg_get_const(engine->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    jrn_record_remove(engine->journal, current);
    (void)reg_remove(engine->registry, id, NULL);
    snprintf(message, cap, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Command *command, char *message, size_t cap) {
    const Field *steps_field = lex_find(command->fields, command->count, "steps");
    int64_t steps = 1;
    int i;
    for (i = 0; i < command->count; i++) {
        if (strcmp(command->fields[i].key, "steps") != 0) return ST_BAD_ARG;
    }
    if (steps_field != NULL) {
        StatusCode status = (StatusCode)lex_parse_int(steps_field->value, 1, 500, &steps);
        if (status != ST_OK) return status;
    }
    if ((int)steps > engine->journal->depth) return ST_EMPTY;
    if (jrn_rollback(engine->registry, engine->journal, (int)steps) != ST_OK) return ST_EMPTY;
    snprintf(message, cap, "OK ROLLBACK steps=%" PRId64, steps);
    return ST_OK;
}
