#include "common.h"

const char *ops_register(Registry *registry, Journal *journal,
                         char tokens[][MAX_TOKEN], int count) {
    if (count != 4) return "SYNTAX";
    const char *id = tokens[1];
    const char *kind = tokens[2];
    const char *error = dom_validate_id(id);
    if (error != NULL) return error;
    error = dom_validate_kind(kind);
    if (error != NULL) return error;
    int64_t score = 0;
    error = dom_parse_score(tokens[3], &score);
    if (error != NULL) return error;
    if (reg_find(registry, id) != NULL) return "EXISTS";
    if (!jrn_record(journal, "register", id, NULL)) return "EMPTY";
    Device device = dom_build(id, kind, score);
    if (!reg_add(registry, &device)) return "EXISTS";
    printf("OK REGISTER id=%s kind=%s score=%" PRId64 " status=active\n",
           id, kind, score);
    return NULL;
}

const char *ops_update(Registry *registry, Journal *journal,
                       char tokens[][MAX_TOKEN], int count) {
    if (count != 4) return "SYNTAX";
    const char *id = tokens[1];
    const char *error = dom_validate_id(id);
    if (error != NULL) return error;
    int64_t score = 0;
    error = dom_parse_score(tokens[2], &score);
    if (error != NULL) return error;
    error = dom_validate_status(tokens[3]);
    if (error != NULL) return error;
    Device *device = reg_find(registry, id);
    if (device == NULL) return "NOT_FOUND";
    const Device previous = *device;
    if (!jrn_record(journal, "update", id, &previous)) return "EMPTY";
    device->score = score;
    snprintf(device->status, sizeof(device->status), "%s", tokens[3]);
    printf("OK UPDATE id=%s score=%" PRId64 " status=%s\n", id, score, tokens[3]);
    return NULL;
}

const char *ops_remove(Registry *registry, Journal *journal,
                       char tokens[][MAX_TOKEN], int count) {
    if (count != 2) return "SYNTAX";
    const char *id = tokens[1];
    const char *error = dom_validate_id(id);
    if (error != NULL) return error;
    Device *device = reg_find(registry, id);
    if (device == NULL) return "NOT_FOUND";
    const Device previous = *device;
    if (!jrn_record(journal, "remove", id, &previous)) return "EMPTY";
    reg_remove(registry, id);
    printf("OK REMOVE id=%s remaining=%d\n", id, reg_size(registry));
    return NULL;
}

const char *ops_scan(Registry *registry, Journal *journal,
                     char tokens[][MAX_TOKEN], int count) {
    if (count != 3) return "SYNTAX";
    const char *id = tokens[1];
    const char *error = dom_validate_id(id);
    if (error != NULL) return error;
    int64_t severity = 0;
    if (lex_parse_int(tokens[2], 1, 5, &severity) != ST_OK) return "BAD_SEVERITY";
    Device *device = reg_find(registry, id);
    if (device == NULL) return "NOT_FOUND";
    const Device previous = *device;
    if (!jrn_record(journal, "scan", id, &previous)) return "EMPTY";
    device->risk += severity * 10;
    device->scans += 1;
    bool quarantined = false;
    if (strcmp(device->status, "active") == 0 && device->risk >= QUARANTINE_RISK) {
        snprintf(device->status, sizeof(device->status), "%s", "quarantined");
        quarantined = true;
    }
    const int alert = severity >= 4 || quarantined ? 1 : 0;
    printf("OK SCAN id=%s severity=%" PRId64 " risk=%" PRId64 " status=%s alert=%d\n",
           id, severity, device->risk, device->status, alert);
    return NULL;
}

const char *ops_rollback(Registry *registry, Journal *journal,
                         char tokens[][MAX_TOKEN], int count) {
    if (count != 2) return "SYNTAX";
    int64_t steps = 0;
    if (lex_parse_int(tokens[1], 1, 1000, &steps) != ST_OK) return "BAD_ARG";
    if (steps > (int64_t)jrn_size(journal)) return "EMPTY";
    for (int64_t index = 0; index < steps; index++) {
        JournalEntry entry;
        if (!jrn_pop(journal, &entry)) return "EMPTY";
        if (strcmp(entry.op, "register") == 0) {
            reg_remove(registry, entry.id);
        } else if (entry.has_previous) {
            reg_restore(registry, &entry.previous);
        }
    }
    printf("OK ROLLBACK steps=%" PRId64 " remaining=%d devices=%d\n",
           steps, jrn_size(journal), reg_size(registry));
    return NULL;
}
