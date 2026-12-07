#include "common.h"

bool ops_register(Registry *reg, Journal *journal, const Frame *frame,
                  char *out, size_t cap, CliError *err) {
    if (reg->count >= REG_CAP) {
        cli_set_error(err, ST_EMPTY, "EMPTY");
        return false;
    }
    if (reg_get(reg, frame->id) != NULL) {
        cli_set_error(err, ST_BAD_ARG, "CONFLICT");
        return false;
    }
    if (!jrn_record(journal, reg, err)) {
        return false;
    }
    if (!reg_add(reg, frame, err)) {
        return false;
    }
    snprintf(out, cap, "OK REGISTER %s rev=%" PRId64, frame->id, jrn_bump(journal));
    return true;
}

bool ops_update(Registry *reg, Journal *journal, const char *id,
                Change *changes, int count, char *out, size_t cap, CliError *err) {
    Frame *current = reg_get(reg, id);
    if (current == NULL) {
        cli_set_error(err, ST_NOT_FOUND, "NOT_FOUND");
        return false;
    }
    Frame candidate = *current;
    for (int index = 0; index < count; index++) {
        Frame next = candidate;
        if (!dom_with_field(&candidate, changes[index].key, changes[index].value,
                            &next, err)) {
            return false;
        }
        candidate = next;
    }
    if (!jrn_record(journal, reg, err)) {
        return false;
    }
    if (!reg_replace(reg, &candidate, err)) {
        return false;
    }
    snprintf(out, cap, "OK UPDATE %s rev=%" PRId64, id, jrn_bump(journal));
    return true;
}

bool ops_remove(Registry *reg, Journal *journal, const char *id,
                char *out, size_t cap, CliError *err) {
    if (reg_get(reg, id) == NULL) {
        cli_set_error(err, ST_NOT_FOUND, "NOT_FOUND");
        return false;
    }
    if (!jrn_record(journal, reg, err)) {
        return false;
    }
    if (!reg_remove(reg, id, err)) {
        return false;
    }
    snprintf(out, cap, "OK REMOVE %s rev=%" PRId64, id, jrn_bump(journal));
    return true;
}

bool ops_rollback(Registry *reg, Journal *journal, int steps,
                  char *out, size_t cap, CliError *err) {
    Snapshot *target = jrn_rewind(journal, steps);
    if (target == NULL) {
        cli_set_error(err, ST_BAD_ARG, "ROLLBACK_RANGE");
        return false;
    }
    if (!reg_restore(reg, target->frames, target->count)) {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    snprintf(out, cap, "OK ROLLBACK steps=%d frames=%d rev=%" PRId64,
             steps, reg->count, jrn_bump(journal));
    return true;
}
