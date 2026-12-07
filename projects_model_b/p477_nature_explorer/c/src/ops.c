#include "common.h"

static OpResult op_failure(StatusCode status) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.status = status;
    return result;
}

static OpResult op_success(const char *id, int64_t value) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.status = ST_OK;
    lex_copy(result.id, sizeof(result.id), id);
    result.value = value;
    return result;
}

OpResult ops_register_species(Registry *registry, Journal *journal,
                              const KvMap *kv) {
    Species species;
    if (dom_build_species(kv, &species) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    if (reg_species_index(registry, species.sid) >= 0) {
        return op_failure(ST_DUP);
    }
    if (reg_add_species(registry, &species) != ST_OK) {
        return op_failure(ST_LIMIT);
    }
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_SPECIES_ADD;
    lex_copy(entry.id, sizeof(entry.id), species.sid);
    jrn_push(journal, &entry);
    return op_success(species.sid, species.rarity);
}

OpResult ops_observe(Registry *registry, Journal *journal, const KvMap *kv) {
    static const char *const KEYS[] = {"oid", "sid", "count", "conf", "weather"};
    if (lex_exact_keys(kv, KEYS, 5) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    int species_slot = reg_species_index(registry, lex_get(kv, "sid"));
    if (species_slot < 0) {
        return op_failure(ST_NOT_FOUND);
    }
    if (reg_find_obs(registry, lex_get(kv, "oid")) != NULL) {
        return op_failure(ST_DUP);
    }
    Observation observation;
    if (dom_build_observation(kv, reg_species_at(registry, species_slot),
                              &observation) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    if (reg_add_obs(registry, &observation) != ST_OK) {
        return op_failure(ST_LIMIT);
    }
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_OBS_ADD;
    lex_copy(entry.id, sizeof(entry.id), observation.oid);
    jrn_push(journal, &entry);
    return op_success(observation.oid, observation.points);
}

static StatusCode apply_update_fields(const KvMap *kv, Observation *revised) {
    const char *count_text = lex_get(kv, "count");
    const char *conf_text = lex_get(kv, "conf");
    const char *weather = lex_get(kv, "weather");
    if (count_text != NULL) {
        int64_t count = 0;
        if (lex_to_int(count_text, 1, 99, &count) != ST_OK) {
            return ST_BAD_ARG;
        }
        revised->count = count;
    }
    if (conf_text != NULL) {
        int64_t conf = 0;
        if (lex_to_int(conf_text, 0, 100, &conf) != ST_OK) {
            return ST_BAD_ARG;
        }
        revised->conf = conf;
    }
    if (weather != NULL) {
        if (!dom_valid_weather(weather)) {
            return ST_BAD_ARG;
        }
        lex_copy(revised->weather, sizeof(revised->weather), weather);
    }
    return ST_OK;
}

OpResult ops_update(Registry *registry, Journal *journal, const KvMap *kv) {
    static const char *const KEYS[] = {"oid", "count", "conf", "weather"};
    if (lex_only_keys(kv, KEYS, 4) != ST_OK || lex_get(kv, "oid") == NULL ||
        kv->count == 1) {
        return op_failure(ST_BAD_ARG);
    }
    const Observation *found = reg_find_obs(registry, lex_get(kv, "oid"));
    if (found == NULL) {
        return op_failure(ST_NOT_FOUND);
    }
    Observation original = *found;
    Observation revised = original;
    if (apply_update_fields(kv, &revised) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    const Species *species = reg_species_at(
        registry, reg_species_index(registry, revised.sid));
    if (species == NULL) {
        return op_failure(ST_NOT_FOUND);
    }
    revised.points = dom_score(species->rarity, revised.count, revised.conf);
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_OBS_UPDATE;
    lex_copy(entry.id, sizeof(entry.id), revised.oid);
    entry.saved = original;
    jrn_push(journal, &entry);
    if (!reg_update_obs(registry, &revised)) {
        return op_failure(ST_NOT_FOUND);
    }
    return op_success(revised.oid, revised.points);
}

OpResult ops_remove(Registry *registry, Journal *journal, const KvMap *kv) {
    static const char *const KEYS[] = {"oid"};
    if (lex_exact_keys(kv, KEYS, 1) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    const Observation *found = reg_find_obs(registry, lex_get(kv, "oid"));
    if (found == NULL) {
        return op_failure(ST_NOT_FOUND);
    }
    Observation saved = *found;
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_OBS_REMOVE;
    lex_copy(entry.id, sizeof(entry.id), saved.oid);
    entry.saved = saved;
    jrn_push(journal, &entry);
    reg_drop_obs(registry, saved.oid);
    return op_success(saved.oid, 0);
}

static void ops_revert(Registry *registry, const JournalEntry *entry) {
    if (entry->kind == JRN_SPECIES_ADD) {
        reg_drop_species(registry, entry->id);
    } else if (entry->kind == JRN_OBS_ADD) {
        reg_drop_obs(registry, entry->id);
    } else if (entry->kind == JRN_OBS_UPDATE) {
        reg_update_obs(registry, &entry->saved);
    } else if (entry->kind == JRN_OBS_REMOVE) {
        reg_add_obs(registry, &entry->saved);
    }
}

OpResult ops_rollback(Registry *registry, Journal *journal, const KvMap *kv) {
    static const char *const KEYS[] = {"n"};
    if (lex_exact_keys(kv, KEYS, 1) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    int64_t count = 0;
    if (lex_to_int(lex_get(kv, "n"), 1, MAX_JOURNAL, &count) != ST_OK) {
        return op_failure(ST_BAD_ARG);
    }
    if (count > jrn_depth(journal)) {
        return op_failure(ST_RANGE);
    }
    for (int64_t step = 0; step < count; step++) {
        JournalEntry entry;
        if (jrn_pop(journal, &entry)) {
            ops_revert(registry, &entry);
        }
    }
    OpResult result = op_success("", 0);
    result.undone = count;
    result.depth = jrn_depth(journal);
    return result;
}
