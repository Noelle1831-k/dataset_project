#include "common.h"

StatusCode ops_register(Registry *registry, JournalLog *journal, const char *id,
                        const char *genre, int64_t confidence, int64_t energy,
                        int64_t tempo, char *line, size_t line_size) {
    if (!dom_ranges_valid(confidence, energy, tempo)) {
        return ST_RANGE;
    }
    if (reg_find(registry, id) >= 0) {
        return ST_DUP_ID;
    }
    Track track;
    dom_make_track(&track, id, genre, confidence, energy, tempo);
    if (!reg_add(registry, &track) || !jrn_record(journal, JOP_REGISTER, id, NULL)) {
        return ST_BAD_ARG;
    }
    snprintf(line, line_size, "OK REGISTERED %s %s %" PRId64, id, genre, confidence);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, JournalLog *journal, const char *id,
                      const int64_t *confidence, const int64_t *energy,
                      const int64_t *tempo, char *line, size_t line_size) {
    Track prior;
    if (!reg_get(registry, id, &prior)) {
        return ST_NOT_FOUND;
    }
    Track candidate;
    dom_apply_updates(&prior, confidence, energy, tempo, &candidate);
    if (!dom_ranges_valid(candidate.confidence, candidate.energy, candidate.tempo)) {
        return ST_RANGE;
    }
    if (!reg_replace(registry, &candidate) ||
        !jrn_record(journal, JOP_UPDATE, id, &prior)) {
        return ST_BAD_ARG;
    }
    snprintf(line, line_size, "OK UPDATED %s %" PRId64 " %" PRId64 " %" PRId64,
             id, candidate.confidence, candidate.energy, candidate.tempo);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, JournalLog *journal, const char *id,
                      char *line, size_t line_size) {
    Track prior;
    if (!reg_remove(registry, id, &prior) ||
        !jrn_record(journal, JOP_REMOVE, id, &prior)) {
        return ST_NOT_FOUND;
    }
    snprintf(line, line_size, "OK REMOVED %s", id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, JournalLog *journal, char *line, size_t line_size) {
    Undo entry;
    if (!jrn_pop(journal, &entry)) {
        return ST_EMPTY;
    }
    if (entry.op == JOP_REGISTER) {
        Track ignored;
        (void)reg_remove(registry, entry.id, &ignored);
        snprintf(line, line_size, "OK ROLLBACK REGISTER %s", entry.id);
    } else if (entry.op == JOP_UPDATE) {
        (void)reg_replace(registry, &entry.prior);
        snprintf(line, line_size, "OK ROLLBACK UPDATE %s", entry.id);
    } else {
        reg_put_back(registry, &entry.prior);
        snprintf(line, line_size, "OK ROLLBACK REMOVE %s", entry.id);
    }
    return ST_OK;
}
