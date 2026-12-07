#include "common.h"

static Job *must_find(OpEngine *eng, const char *id) {
    Job *job = reg_find(eng->reg, id);
    if (job == NULL) {
        err_set("NOT_FOUND");
    }
    return job;
}

static StatusCode commit(OpEngine *eng, const char *op) {
    Job *rows = NULL;
    int count = 0;
    reg_snapshot(eng->reg, &rows, &count);
    return jrn_record(eng->jrn, op, rows, count);
}

StatusCode ops_register(OpEngine *eng, const PairSet *pairs, char *out, size_t cap) {
    const char *id = lex_value(pairs, "id");
    if (reg_find(eng->reg, id) != NULL) {
        err_set("DUP_ID");
        return ST_BAD_ARG;
    }
    if (lex_check_id(id) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t size = 0;
    int64_t priority = 0;
    if (lex_int(lex_value(pairs, "size"), 0, 1000000, "BAD_SIZE", &size) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_int(lex_value(pairs, "priority"), 0, 100, "BAD_PRIORITY", &priority) != ST_OK) {
        return ST_BAD_ARG;
    }
    Job job;
    if (dom_make_job(&job, id, lex_value(pairs, "src"), lex_value(pairs, "dest"),
                     lex_value(pairs, "freq"), size, priority) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (commit(eng, "REGISTER") != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_add(eng->reg, &job) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(out, cap, "OK REGISTERED id=%s total=%d", job.id, eng->reg->count);
    return ST_OK;
}

StatusCode ops_update(OpEngine *eng, const PairSet *pairs, char *out, size_t cap) {
    Job *job = must_find(eng, lex_value(pairs, "id"));
    if (job == NULL) {
        return ST_BAD_ARG;
    }
    const char *field = lex_value(pairs, "field");
    const char *raw = lex_value(pairs, "value");
    bool numeric = false;
    int64_t number = 0;
    const char *text = NULL;
    if (strcmp(field, "priority") == 0) {
        if (lex_int(raw, 0, 100, "BAD_PRIORITY", &number) != ST_OK) {
            return ST_BAD_ARG;
        }
        numeric = true;
    } else if (strcmp(field, "size") == 0) {
        if (lex_int(raw, 0, 1000000, "BAD_SIZE", &number) != ST_OK) {
            return ST_BAD_ARG;
        }
        numeric = true;
    } else if (strcmp(field, "freq") == 0) {
        if (dom_check_freq(raw) != ST_OK) {
            return ST_BAD_ARG;
        }
        text = raw;
    } else if (strcmp(field, "dest") == 0) {
        text = raw;
    } else {
        err_set("BAD_FIELD");
        return ST_BAD_ARG;
    }
    if (commit(eng, "UPDATE") != ST_OK) {
        return ST_BAD_ARG;
    }
    if (strcmp(field, "priority") == 0) {
        job->priority = number;
    } else if (strcmp(field, "size") == 0) {
        job->size = number;
    } else if (strcmp(field, "freq") == 0) {
        snprintf(job->freq, sizeof(job->freq), "%s", text);
    } else {
        snprintf(job->dest, sizeof(job->dest), "%s", text);
    }
    if (numeric) {
        snprintf(out, cap, "OK UPDATED id=%s field=%s value=%" PRId64,
                 job->id, field, number);
    } else {
        snprintf(out, cap, "OK UPDATED id=%s field=%s value=%s", job->id, field, text);
    }
    return ST_OK;
}

StatusCode ops_remove(OpEngine *eng, const PairSet *pairs, char *out, size_t cap) {
    Job *job = must_find(eng, lex_value(pairs, "id"));
    if (job == NULL) {
        return ST_BAD_ARG;
    }
    char id[ID_MAX + 1];
    snprintf(id, sizeof(id), "%s", job->id);
    if (commit(eng, "REMOVE") != ST_OK) {
        return ST_BAD_ARG;
    }
    reg_remove(eng->reg, id);
    snprintf(out, cap, "OK REMOVED id=%s total=%d", id, eng->reg->count);
    return ST_OK;
}

StatusCode ops_run(OpEngine *eng, const PairSet *pairs, char *out, size_t cap) {
    Job *job = must_find(eng, lex_value(pairs, "id"));
    if (job == NULL) {
        return ST_BAD_ARG;
    }
    const char *result = lex_value(pairs, "result");
    if (strcmp(result, "ok") != 0 && strcmp(result, "fail") != 0) {
        err_set("BAD_RESULT");
        return ST_BAD_ARG;
    }
    int64_t amount = 0;
    if (lex_int(lex_value(pairs, "bytes"), 0, 1000000000, "BAD_BYTES", &amount) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (commit(eng, "RUN") != ST_OK) {
        return ST_BAD_ARG;
    }
    job->runs += 1;
    snprintf(job->last, sizeof(job->last), "%s", result);
    if (strcmp(result, "ok") == 0) {
        job->bytes += amount;
        dom_settle(job);
    } else {
        dom_bump(job);
    }
    snprintf(out, cap,
             "OK RAN id=%s result=%s status=%s runs=%" PRId64 " failures=%" PRId64
             " bytes=%" PRId64,
             job->id, result, job->status, job->runs, job->failures, job->bytes);
    return ST_OK;
}

StatusCode ops_rollback(OpEngine *eng, const PairSet *pairs, char *out, size_t cap) {
    int64_t steps = 0;
    if (lex_int(lex_value(pairs, "steps"), 1, 100, "BAD_STEPS", &steps) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (eng->jrn->depth == 0) {
        err_set("NO_HISTORY");
        return ST_BAD_ARG;
    }
    if (steps > eng->jrn->depth) {
        err_set("BAD_STEPS");
        return ST_BAD_ARG;
    }
    Job *rows = NULL;
    int count = 0;
    if (jrn_replay(eng->jrn, (int)steps, &rows, &count) != ST_OK) {
        return ST_BAD_ARG;
    }
    reg_restore(eng->reg, rows, count);
    free(rows);
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " restored=%d", steps, eng->reg->count);
    return ST_OK;
}
