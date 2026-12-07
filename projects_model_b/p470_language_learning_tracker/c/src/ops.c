#include "common.h"

StatusCode ops_register(Registry *registry, Journal *journal, const char *id,
                        const char *name, int64_t target, Output *out) {
    if (reg_contains(registry, id)) {
        out_error(out, "DUPLICATE");
        return ST_DUPLICATE;
    }
    Learner learner;
    dom_init(&learner, id, name, target);
    if (!reg_add(registry, &learner)) {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    jrn_record(journal, "REGISTER", id, NULL);
    out_add(out, "OK REGISTER id=%s", id);
    return ST_OK;
}

StatusCode ops_log(Registry *registry, Journal *journal, const char *id,
                   int64_t minutes, int64_t vocab, int64_t grammar, Output *out) {
    Learner *learner = reg_get(registry, id);
    if (learner == NULL) {
        out_error(out, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (learner->status == DOM_PAUSED) {
        out_error(out, "PAUSED");
        return ST_PAUSED;
    }
    Learner before = *learner;
    learner->sessions += 1;
    learner->minutes += minutes;
    learner->vocab += vocab;
    learner->grammar += grammar;
    jrn_record(journal, "LOG", id, &before);
    out_add(out, "OK LOG id=%s sessions=%" PRId64 " minutes=%" PRId64
             " vocab=%" PRId64 " grammar=%" PRId64, id, learner->sessions,
             learner->minutes, learner->vocab, learner->grammar);
    const char *alert = dom_crossing_alert(&before, learner);
    if (alert != NULL) {
        out_add(out, "ALERT id=%s code=%s", id, alert);
    }
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const char *id,
                      const char *field, const char *value, Output *out) {
    Learner *learner = reg_get(registry, id);
    if (learner == NULL) {
        out_error(out, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Learner before = *learner;
    if (strcmp(field, "name") == 0) {
        if (!lex_is_name(value)) {
            out_error(out, "BAD_ARG");
            return ST_BAD_ARG;
        }
        snprintf(learner->name, sizeof(learner->name), "%s", value);
    } else if (strcmp(field, "target") == 0) {
        int64_t target = 0;
        if (!lex_to_i64(value, 1, 10000, &target)) {
            out_error(out, "BAD_ARG");
            return ST_BAD_ARG;
        }
        learner->target = target;
    } else if (strcmp(field, "status") == 0) {
        if (strcmp(value, "active") == 0) {
            learner->status = DOM_ACTIVE;
        } else if (strcmp(value, "paused") == 0) {
            learner->status = DOM_PAUSED;
        } else {
            out_error(out, "BAD_ARG");
            return ST_BAD_ARG;
        }
    } else {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    jrn_record(journal, "UPDATE", id, &before);
    out_add(out, "OK UPDATE id=%s field=%s value=%s", id, field, value);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const char *id,
                      Output *out) {
    Learner *learner = reg_get(registry, id);
    if (learner == NULL) {
        out_error(out, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Learner before = *learner;
    reg_remove(registry, id);
    jrn_record(journal, "REMOVE", id, &before);
    out_add(out, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(Journal *journal, Registry *registry, int64_t steps,
                        Output *out) {
    int64_t restored = jrn_replay(journal, registry, steps);
    out_add(out, "OK ROLLBACK steps=%" PRId64 " restored=%" PRId64,
             steps, restored);
    return ST_OK;
}
