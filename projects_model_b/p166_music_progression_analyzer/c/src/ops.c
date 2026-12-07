#include "common.h"

static const char *MUTATION_KEYS[] = {"id", "key", "mode", "chords"};

static bool chords_equal(const Chord *chords, int count, const Track *track) {
    if (count != track->length) {
        return false;
    }
    for (int i = 0; i < count; ++i) {
        if (strcmp(chords[i].root, track->chords[i].root) != 0 ||
            strcmp(chords[i].quality, track->chords[i].quality) != 0) {
            return false;
        }
    }
    return true;
}

StatusCode ops_define(Registry *reg, Journal *journal, const ParsedLine *parsed) {
    StatusCode status;
    Chord chords[MAX_CHORDS];
    int count = 0;
    Track track;
    const char *ident;
    const char *key;
    const char *mode;
    status = lex_reject_unknown(parsed, MUTATION_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(parsed, MUTATION_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    ident = lex_value(parsed, "id");
    key = lex_value(parsed, "key");
    mode = lex_value(parsed, "mode");
    status = dom_parse_chords(lex_value(parsed, "chords"), chords, &count);
    if (status != ST_OK) {
        return status;
    }
    status = dom_build_track(&track, ident, key, mode, chords, count);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(reg, ident) >= 0) {
        return ST_DUPLICATE;
    }
    jrn_record(journal, reg);
    status = reg_insert(reg, &track);
    if (status != ST_OK) {
        journal->count -= 1;
        return status;
    }
    reg_bump(reg);
    printf("DEFINE ok=1 id=%s version=%" PRId64 "\n", track.ident, reg_version(reg));
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *parsed) {
    StatusCode status;
    int index;
    const Track *old;
    const char *key;
    const char *mode;
    Chord chords[MAX_CHORDS];
    int count;
    bool changed;
    Track fresh;
    status = lex_reject_unknown(parsed, MUTATION_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(parsed, MUTATION_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    if (!lex_has(parsed, "key") && !lex_has(parsed, "mode") && !lex_has(parsed, "chords")) {
        return ST_BAD_ARG;
    }
    index = reg_find(reg, lex_value(parsed, "id"));
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    old = &reg->tracks[index];
    key = lex_has(parsed, "key") ? lex_value(parsed, "key") : old->key;
    mode = lex_has(parsed, "mode") ? lex_value(parsed, "mode") : old->mode;
    count = old->length;
    memcpy(chords, old->chords, (size_t)count * sizeof(Chord));
    if (lex_has(parsed, "chords")) {
        status = dom_parse_chords(lex_value(parsed, "chords"), chords, &count);
        if (status != ST_OK) {
            return status;
        }
    }
    changed = strcmp(key, old->key) != 0 || strcmp(mode, old->mode) != 0 ||
              !chords_equal(chords, count, old);
    if (!changed) {
        printf("UPDATE ok=1 id=%s changed=0 version=%" PRId64 "\n",
               old->ident, reg_version(reg));
        return ST_OK;
    }
    status = dom_build_track(&fresh, old->ident, key, mode, chords, count);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, reg);
    reg_replace(reg, &fresh);
    reg_bump(reg);
    printf("UPDATE ok=1 id=%s changed=1 version=%" PRId64 "\n",
           fresh.ident, reg_version(reg));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *parsed) {
    StatusCode status;
    static const char *ID_KEYS[] = {"id"};
    const char *ident;
    status = lex_reject_unknown(parsed, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(parsed, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    ident = lex_value(parsed, "id");
    if (reg_find(reg, ident) < 0) {
        return ST_NOT_FOUND;
    }
    jrn_record(journal, reg);
    status = reg_remove(reg, ident);
    if (status != ST_OK) {
        journal->count -= 1;
        return status;
    }
    reg_bump(reg);
    printf("REMOVE ok=1 id=%s version=%" PRId64 "\n", ident, reg_version(reg));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *parsed) {
    StatusCode status;
    static const char *ROLLBACK_KEYS[] = {"n"};
    int64_t raw_steps;
    int steps;
    Snapshot restored;
    status = lex_reject_unknown(parsed, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int64(lex_has(parsed, "n") ? lex_value(parsed, "n") : "1",
                             1, 1000, &raw_steps);
    if (status != ST_OK) {
        return status;
    }
    steps = (int)raw_steps;
    if (!jrn_can_rollback(journal, steps)) {
        return ST_NO_HISTORY;
    }
    status = jrn_rollback(journal, reg, steps, &restored);
    if (status != ST_OK) {
        return status;
    }
    printf("ROLLBACK ok=1 reverted=%d version=%" PRId64 " tracks=%d\n",
           steps, restored.version, reg_count(reg));
    return ST_OK;
}
