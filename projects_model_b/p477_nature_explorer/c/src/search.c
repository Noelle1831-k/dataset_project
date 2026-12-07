#include "common.h"

StatusCode srch_parse_filters(const KvMap *kv, bool allow_conf, Filters *out) {
    memset(out, 0, sizeof(*out));
    for (int i = 0; i < kv->count; i++) {
        const char *key = kv->items[i].key;
        if (strcmp(key, "habitat") == 0 || strcmp(key, "kind") == 0) {
            continue;
        }
        if (allow_conf &&
            (strcmp(key, "min_conf") == 0 || strcmp(key, "max_conf") == 0)) {
            continue;
        }
        return ST_BAD_ARG;
    }
    const char *habitat = lex_get(kv, "habitat");
    if (habitat != NULL) {
        if (!dom_valid_habitat(habitat)) {
            return ST_BAD_ARG;
        }
        out->has_habitat = true;
        lex_copy(out->habitat, sizeof(out->habitat), habitat);
    }
    const char *kind = lex_get(kv, "kind");
    if (kind != NULL) {
        if (!dom_valid_kind(kind)) {
            return ST_BAD_ARG;
        }
        out->has_kind = true;
        lex_copy(out->kind, sizeof(out->kind), kind);
    }
    if (allow_conf) {
        const char *min_text = lex_get(kv, "min_conf");
        const char *max_text = lex_get(kv, "max_conf");
        if (min_text != NULL) {
            if (lex_to_int(min_text, 0, 100, &out->min_conf) != ST_OK) {
                return ST_BAD_ARG;
            }
            out->has_min = true;
        }
        if (max_text != NULL) {
            if (lex_to_int(max_text, 0, 100, &out->max_conf) != ST_OK) {
                return ST_BAD_ARG;
            }
            out->has_max = true;
        }
        if (out->has_min && out->has_max && out->min_conf > out->max_conf) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static bool observation_matches(const Registry *registry,
                                const Observation *observation,
                                const Filters *filters) {
    const Species *species = reg_species_at(
        registry, reg_species_index(registry, observation->sid));
    if (species == NULL) {
        return false;
    }
    if (filters->has_habitat &&
        strcmp(species->habitat, filters->habitat) != 0) {
        return false;
    }
    if (filters->has_kind && strcmp(species->kind, filters->kind) != 0) {
        return false;
    }
    if (filters->has_min && observation->conf < filters->min_conf) {
        return false;
    }
    if (filters->has_max && observation->conf > filters->max_conf) {
        return false;
    }
    return true;
}

int srch_select(const Registry *registry, const Filters *filters,
                const Observation **out, int capacity) {
    int count = 0;
    for (int slot = 0; slot < reg_obs_slots(registry); slot++) {
        const Observation *observation = reg_obs_at(registry, slot);
        if (observation == NULL ||
            !observation_matches(registry, observation, filters)) {
            continue;
        }
        if (count < capacity) {
            out[count] = observation;
        }
        count++;
    }
    return count > capacity ? capacity : count;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->points != b->points) {
        return a->points > b->points ? -1 : 1;
    }
    if (a->rarity != b->rarity) {
        return a->rarity > b->rarity ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

int srch_rank(const Registry *registry, int64_t limit, const Filters *filters,
              RankRow *rows, int capacity) {
    RankRow *pool = (RankRow *)malloc(sizeof(RankRow) * MAX_SPECIES);
    if (pool == NULL) {
        return 0;
    }
    int total = 0;
    for (int index = 0; index < MAX_SPECIES; index++) {
        const Species *species = reg_species_at(registry, index);
        if (species == NULL) {
            continue;
        }
        if (filters->has_habitat &&
            strcmp(species->habitat, filters->habitat) != 0) {
            continue;
        }
        if (filters->has_kind && strcmp(species->kind, filters->kind) != 0) {
            continue;
        }
        int bucket_count = 0;
        const int *bucket = reg_bucket_slots(registry, index, &bucket_count);
        if (bucket == NULL || bucket_count == 0) {
            continue;
        }
        int64_t points = 0;
        for (int i = 0; i < bucket_count; i++) {
            const Observation *observation = reg_obs_at(registry, bucket[i]);
            if (observation != NULL) {
                points += observation->points;
            }
        }
        RankRow *row = &pool[total];
        memset(row, 0, sizeof(*row));
        lex_copy(row->sid, sizeof(row->sid), species->sid);
        lex_copy(row->name, sizeof(row->name), species->name);
        row->rarity = species->rarity;
        row->points = points;
        row->observations = bucket_count;
        total++;
    }
    qsort(pool, (size_t)total, sizeof(RankRow), compare_rows);
    int emit = total;
    if (emit > (int)limit) {
        emit = (int)limit;
    }
    if (emit > capacity) {
        emit = capacity;
    }
    for (int i = 0; i < emit; i++) {
        rows[i] = pool[i];
    }
    free(pool);
    return emit;
}
