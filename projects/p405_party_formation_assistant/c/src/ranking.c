#include "app.h"

static int rank_compare(const void *left, const void *right) {
    const Character *a = (const Character *)left;
    const Character *b = (const Character *)right;
    if (a->power != b->power) {
        return a->power > b->power ? -1 : 1;
    }
    if (a->synergy != b->synergy) {
        return a->synergy > b->synergy ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static int id_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int power_of(const Store *store, int id) {
    int i = 0;
    while (i < store->count) {
        if (store->roster[i].id == id) {
            return store->roster[i].power;
        }
        i += 1;
    }
    return 0;
}

static int score_of(const Store *store, const int *ids, int count) {
    return evaluate_party(store, ids, count).total;
}

int top_k(const Store *store, int k, Character *out, int max_out) {
    int take;
    int i;
    if (k <= 0 || store->count == 0 || max_out <= 0) {
        return 0;
    }
    Character *copy = (Character *)malloc(sizeof(Character) * (size_t)store->count);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, store->roster, sizeof(Character) * (size_t)store->count);
    qsort(copy, (size_t)store->count, sizeof(Character), rank_compare);
    take = k;
    if (take > store->count) {
        take = store->count;
    }
    if (take > max_out) {
        take = max_out;
    }
    for (i = 0; i < take; i += 1) {
        out[i] = copy[i];
    }
    free(copy);
    return take;
}

static int is_selected(const int *selected, int count, int id) {
    int i = 0;
    while (i < count) {
        if (selected[i] == id) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

static PartyResult greedy_picks(const Store *store, int maxsize) {
    PartyResult result;
    int pool[MAX_ROSTER];
    int pool_count = store->count;
    int selected[MAX_PARTY];
    int selected_count = 0;
    int i;
    result.score = 0;
    result.size = 0;
    for (i = 0; i < pool_count; i += 1) {
        pool[i] = store->roster[i].id;
    }
    qsort(pool, (size_t)pool_count, sizeof(int), id_compare);
    while (selected_count < maxsize) {
        int best_index = -1;
        int best_score = 0;
        int best_power = 0;
        int best_id = 0;
        int p = 0;
        while (p < pool_count) {
            int trial[MAX_PARTY];
            int t;
            int score;
            int better;
            int cand_power;
            if (is_selected(selected, selected_count, pool[p])) {
                p += 1;
                continue;
            }
            for (t = 0; t < selected_count; t += 1) {
                trial[t] = selected[t];
            }
            trial[selected_count] = pool[p];
            score = score_of(store, trial, selected_count + 1);
            cand_power = power_of(store, pool[p]);
            better = best_index < 0;
            if (!better && score > best_score) {
                better = 1;
            }
            if (!better && score == best_score && cand_power > best_power) {
                better = 1;
            }
            if (!better && score == best_score && cand_power == best_power &&
                pool[p] < best_id) {
                better = 1;
            }
            if (better) {
                best_index = p;
                best_score = score;
                best_power = cand_power;
                best_id = pool[p];
            }
            p += 1;
        }
        if (best_index < 0) {
            break;
        }
        selected[selected_count] = pool[best_index];
        selected_count += 1;
    }
    for (i = 0; i < selected_count; i += 1) {
        result.ids[i] = selected[i];
    }
    result.size = selected_count;
    return result;
}

static PartyResult improve_party(const Store *store, PartyResult picks) {
    int pool[MAX_ROSTER];
    int pool_count = store->count;
    int i;
    int passes = 0;
    int improved = 1;
    for (i = 0; i < pool_count; i += 1) {
        pool[i] = store->roster[i].id;
    }
    qsort(pool, (size_t)pool_count, sizeof(int), id_compare);
    while (improved && passes < 4) {
        int slots[MAX_PARTY];
        int slot_count = picks.size;
        int s;
        improved = 0;
        passes += 1;
        for (i = 0; i < slot_count; i += 1) {
            slots[i] = picks.ids[i];
        }
        qsort(slots, (size_t)slot_count, sizeof(int), id_compare);
        for (s = 0; s < slot_count; s += 1) {
            int slot = slots[s];
            int base[MAX_PARTY];
            int base_count = 0;
            int best_score;
            int best_id = -1;
            int p;
            for (i = 0; i < picks.size; i += 1) {
                if (picks.ids[i] != slot) {
                    base[base_count] = picks.ids[i];
                    base_count += 1;
                }
            }
            best_score = score_of(store, base, base_count);
            for (p = 0; p < pool_count; p += 1) {
                int trial[MAX_PARTY];
                int t;
                int score;
                if (is_selected(base, base_count, pool[p])) {
                    continue;
                }
                for (t = 0; t < base_count; t += 1) {
                    trial[t] = base[t];
                }
                trial[base_count] = pool[p];
                score = score_of(store, trial, base_count + 1);
                if (score > best_score) {
                    best_score = score;
                    best_id = pool[p];
                }
            }
            if (best_id >= 0) {
                for (i = 0; i < base_count; i += 1) {
                    picks.ids[i] = base[i];
                }
                picks.ids[base_count] = best_id;
                picks.size = base_count + 1;
                improved = 1;
            }
        }
    }
    qsort(picks.ids, (size_t)picks.size, sizeof(int), id_compare);
    picks.score = score_of(store, picks.ids, picks.size);
    return picks;
}

PartyResult build_party(const Store *store, int maxsize) {
    PartyResult result;
    result.score = 0;
    result.size = 0;
    if (store->count == 0 || maxsize <= 0) {
        return result;
    }
    result = greedy_picks(store, maxsize);
    result = improve_party(store, result);
    return result;
}
