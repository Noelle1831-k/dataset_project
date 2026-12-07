#include "common.h"

StatusCode ops_register(OperationEngine *engine, const char *pid, const char *name,
                        const char *plan, int64_t baseline, char *out, size_t cap) {
    if (reg_get(engine->registry, pid) != NULL) {
        return ST_DUP_ID;
    }
    Patient patient;
    StatusCode status = dom_build_patient(pid, name, plan, baseline, &patient);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(engine->journal, pid, "REGISTER", NULL);
    status = reg_insert(engine->registry, &patient);
    if (status != ST_OK) {
        return status;
    }
    Patient *stored = reg_get(engine->registry, pid);
    snprintf(out, cap, "OK REGISTERED id=%s score=%" PRId64 " status=%s",
             stored->pid, patient_score(stored), stored->status);
    return ST_OK;
}

StatusCode ops_milestone(OperationEngine *engine, const char *pid, const char *kind,
                         int64_t points, char *out, size_t cap) {
    Patient *patient = NULL;
    StatusCode status = reg_require(engine->registry, pid, &patient);
    if (status != ST_OK) {
        return status;
    }
    Patient snapshot = patient_clone(patient);
    status = dom_add_milestone(patient, kind, points);
    if (status != ST_OK) {
        patient_free(&snapshot);
        return status;
    }
    jrn_record(engine->journal, pid, "MILESTONE", &snapshot);
    patient_free(&snapshot);
    int seq = patient->milestones[patient->milestone_count - 1].seq;
    snprintf(out, cap, "OK MILESTONE id=%s seq=%d score=%" PRId64 " adherence_bps=%" PRId64,
             patient->pid, seq, patient_score(patient), patient_adherence(patient));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *pid, const char *status,
                      char *out, size_t cap) {
    Patient *patient = NULL;
    StatusCode result = reg_require(engine->registry, pid, &patient);
    if (result != ST_OK) {
        return result;
    }
    Patient snapshot = patient_clone(patient);
    char old_status[STATUS_CAP];
    strcpy(old_status, patient->status);
    result = dom_change_status(patient, status);
    if (result != ST_OK) {
        patient_free(&snapshot);
        return result;
    }
    jrn_record(engine->journal, pid, "UPDATE", &snapshot);
    patient_free(&snapshot);
    int old_slot = strcmp(old_status, kStatusActive) == 0 ? 0
        : strcmp(old_status, kStatusHold) == 0 ? 1 : 2;
    int new_slot = strcmp(patient->status, kStatusActive) == 0 ? 0
        : strcmp(patient->status, kStatusHold) == 0 ? 1 : 2;
    engine->registry->status_counts[old_slot] -= 1;
    engine->registry->status_counts[new_slot] += 1;
    snprintf(out, cap, "OK UPDATED id=%s status=%s", patient->pid, patient->status);
    return ST_OK;
}

StatusCode ops_report(OperationEngine *engine, const char *pid, char *out, size_t cap) {
    Patient *patient = NULL;
    StatusCode status = reg_require(engine->registry, pid, &patient);
    if (status != ST_OK) {
        return status;
    }
    met_report(patient, out, cap);
    return ST_OK;
}

static void ops_replay(OperationEngine *engine, Event **events, int count) {
    for (int i = count - 1; i >= 0; --i) {
        Event *event = events[i];
        if (!event->has_prev) {
            reg_remove(engine->registry, event->pid);
        } else {
            reg_restore(engine->registry, &event->prev);
        }
    }
}

StatusCode ops_rollback(OperationEngine *engine, const char *pid, int64_t steps,
                        char *out, size_t cap) {
    if (pid != NULL && reg_get(engine->registry, pid) == NULL) {
        return ST_NOT_FOUND;
    }
    if (jrn_empty(engine->journal) || steps <= 0) {
        return ST_EMPTY;
    }
    int count = 0;
    Event **events = pid == NULL
        ? jrn_last_global(engine->journal, (int)steps, &count)
        : jrn_last_for(engine->journal, pid, (int)steps, &count);
    if (events == NULL || count == 0) {
        free(events);
        return ST_EMPTY;
    }
    ops_replay(engine, events, count);
    int removed = jrn_drop(engine->journal, events, count);
    free(events);
    reg_retally(engine->registry);
    if (pid != NULL) {
        Patient *restored = reg_get(engine->registry, pid);
        int64_t score = restored == NULL ? 0 : patient_score(restored);
        snprintf(out, cap, "OK ROLLBACK id=%s reverted=%d score=%" PRId64,
                 pid, removed, score);
    } else {
        snprintf(out, cap, "OK ROLLBACK scope=global reverted=%d patients=%d",
                 removed, engine->registry->count);
    }
    return ST_OK;
}
