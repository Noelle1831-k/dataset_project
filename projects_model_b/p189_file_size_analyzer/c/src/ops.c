#include "common.h"

static StatusCode push_registered(OutLines *out, const Record *record) {
    return out_pushf(out, "OK REGISTER id=%" PRId64, record->id);
}

StatusCode ops_execute(const Request *request, Registry *registry,
                       Journal *journal, OutLines *out) {
    if (strcmp(request->cmd, "REGISTER") == 0) {
        Record record;
        if (dom_build_record(request->id, request->path, request->size,
                             request->category, &record) != ST_OK) return ST_BAD_ARG;
        StatusCode added = reg_add(registry, &record);
        if (added != ST_OK) return added;
        jrn_push(journal, "REGISTER", record.id, NULL);
        return push_registered(out, &record);
    }
    if (strcmp(request->cmd, "UPDATE") == 0) {
        Record *old = reg_get(registry, request->id);
        if (old == NULL) return ST_NOT_FOUND;
        Record snapshot = *old;
        Record record;
        if (dom_build_record(old->id, old->path, request->size,
                             request->category, &record) != ST_OK) return ST_BAD_ARG;
        reg_put(registry, &record);
        jrn_push(journal, "UPDATE", record.id, &snapshot);
        return out_pushf(out, "OK UPDATE id=%" PRId64, record.id);
    }
    if (strcmp(request->cmd, "REMOVE") == 0) {
        Record *old = reg_get(registry, request->id);
        if (old == NULL) return ST_NOT_FOUND;
        Record snapshot = *old;
        reg_discard(registry, snapshot.id);
        jrn_push(journal, "REMOVE", snapshot.id, &snapshot);
        return out_pushf(out, "OK REMOVE id=%" PRId64, snapshot.id);
    }
    if (strcmp(request->cmd, "FILTER") == 0) {
        size_t total = 0;
        Record *records = reg_records(registry, &total);
        Record *rows = NULL;
        size_t found = 0;
        StatusCode status = srch_filter(records, total, request->category,
                                        request->low, request->high,
                                        &rows, &found);
        free(records);
        if (status != ST_OK) return status;
        status = met_push_filter(out, rows, found);
        free(rows);
        return status;
    }
    if (strcmp(request->cmd, "LEADERBOARD") == 0) {
        size_t total = 0;
        Record *records = reg_records(registry, &total);
        Record *rows = NULL;
        size_t found = 0;
        StatusCode status = srch_leaderboard(records, total, request->limit,
                                             &rows, &found);
        free(records);
        if (status != ST_OK) return status;
        status = met_push_leaderboard(out, rows, found);
        free(rows);
        return status;
    }
    if (strcmp(request->cmd, "REPORT") == 0) {
        size_t total = 0;
        Record *records = reg_records(registry, &total);
        char line[512];
        StatusCode status = met_report_line(records, total, line, sizeof(line));
        free(records);
        if (status != ST_OK) return status;
        return out_pushf(out, "%s", line);
    }
    if (strcmp(request->cmd, "ROLLBACK") == 0) {
        int64_t actual = jrn_rollback(journal, registry, request->steps);
        return out_pushf(out, "ROLLBACK count=%" PRId64, actual);
    }
    return ST_SYNTAX;
}
