#include "common.h"

static StatusCode ops_add(Registry *reg, Journal *journal, const Command *command,
                          char *line, size_t cap) {
    Record record;
    StatusCode status;
    if (command->argc != 4) return ST_SYNTAX;
    status = dom_make_record(command->args[0], command->args[1],
                             command->args[2], command->args[3], &record);
    if (status != ST_OK) return status;
    if (reg_find(reg, record.id) >= 0) return ST_DUPLICATE;
    if (reg_size(reg) >= MAX_RECORDS) return ST_CAPACITY;
    status = jrn_capture(reg, journal);
    if (status != ST_OK) return status;
    status = reg_add(reg, &record);
    if (status != ST_OK) return status;
    snprintf(line, cap,
             "OK ADD id=%" PRId64 " group=%s value=%" PRId64 " tag=%s revision=%" PRId64,
             record.id, record.group, record.value, record.tag, reg->revision);
    return ST_OK;
}

static StatusCode ops_update(Registry *reg, Journal *journal, const Command *command,
                             char *line, size_t cap) {
    Record record;
    StatusCode status;
    if (command->argc != 4) return ST_SYNTAX;
    status = dom_make_record(command->args[0], command->args[1],
                             command->args[2], command->args[3], &record);
    if (status != ST_OK) return status;
    if (reg_find(reg, record.id) < 0) return ST_NOT_FOUND;
    status = jrn_capture(reg, journal);
    if (status != ST_OK) return status;
    reg_update(reg, &record);
    snprintf(line, cap,
             "OK UPDATE id=%" PRId64 " group=%s value=%" PRId64 " tag=%s revision=%" PRId64,
             record.id, record.group, record.value, record.tag, reg->revision);
    return ST_OK;
}

static StatusCode ops_remove(Registry *reg, Journal *journal, const Command *command,
                             char *line, size_t cap) {
    int64_t id;
    StatusCode status;
    if (command->argc != 1) return ST_SYNTAX;
    status = lex_parse_i64(command->args[0], 1, 1000000, ST_BAD_ID, &id);
    if (status != ST_OK) return status;
    if (reg_find(reg, id) < 0) return ST_NOT_FOUND;
    status = jrn_capture(reg, journal);
    if (status != ST_OK) return status;
    reg_remove(reg, id);
    snprintf(line, cap, "OK REMOVE id=%" PRId64 " revision=%" PRId64, id, reg->revision);
    return ST_OK;
}

static StatusCode ops_rollback(Registry *reg, Journal *journal, const Command *command,
                               char *line, size_t cap) {
    int64_t parsed = 1;
    int steps;
    StatusCode status;
    if (command->argc > 1) return ST_SYNTAX;
    if (command->argc == 1) {
        status = lex_parse_i64(command->args[0], 1, 100, ST_BAD_ARG, &parsed);
        if (status != ST_OK) return status;
    }
    steps = (int)parsed;
    int restored = jrn_rollback(reg, journal, steps);
    if (restored == 0) return ST_EMPTY_HISTORY;
    snprintf(line, cap, "OK ROLLBACK restored=%d revision=%" PRId64,
             restored, reg->revision);
    return ST_OK;
}

StatusCode ops_handle(Registry *reg, Journal *journal, const Command *command,
                      char *line, size_t cap) {
    if (strcmp(command->cmd, "ADD") == 0) return ops_add(reg, journal, command, line, cap);
    if (strcmp(command->cmd, "UPDATE") == 0) return ops_update(reg, journal, command, line, cap);
    if (strcmp(command->cmd, "REMOVE") == 0) return ops_remove(reg, journal, command, line, cap);
    if (strcmp(command->cmd, "ROLLBACK") == 0) return ops_rollback(reg, journal, command, line, cap);
    return ST_UNKNOWN;
}
