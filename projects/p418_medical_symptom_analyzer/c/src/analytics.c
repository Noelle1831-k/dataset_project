#include "app.h"

static int match_visible(const Store *store, size_t case_index, int match_index,
                         const char *patient) {
    if (patient != NULL && strcmp(store->cases[case_index].patient, patient) != 0) {
        return 0;
    }
    return match_index < store->cases[case_index].match_count;
}

static int seen_earlier_match(const Store *store, size_t case_index, int match_index,
                              const char *cond_id, const char *patient) {
    size_t ci = 0;
    for (ci = 0; ci <= case_index; ci += 1) {
        int limit = store->cases[ci].match_count;
        int mi = 0;
        if (patient != NULL && strcmp(store->cases[ci].patient, patient) != 0) {
            continue;
        }
        if (ci == case_index) {
            limit = match_index;
        }
        for (mi = 0; mi < limit; mi += 1) {
            if (strcmp(store->cases[ci].matches[mi].cond_id, cond_id) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

static void top_match_id(const Store *store, const char *patient, char *out) {
    int best_count = 0;
    size_t ci = 0;
    strcpy(out, "-");
    for (ci = 0; ci < store->case_size; ci += 1) {
        int mi = 0;
        for (mi = 0; mi < store->cases[ci].match_count; mi += 1) {
            int count = 0;
            size_t cj = 0;
            if (!match_visible(store, ci, mi, patient)) {
                continue;
            }
            if (seen_earlier_match(store, ci, mi, store->cases[ci].matches[mi].cond_id, patient)) {
                continue;
            }
            for (cj = 0; cj < store->case_size; cj += 1) {
                int mj = 0;
                if (patient != NULL && strcmp(store->cases[cj].patient, patient) != 0) {
                    continue;
                }
                for (mj = 0; mj < store->cases[cj].match_count; mj += 1) {
                    if (strcmp(store->cases[cj].matches[mj].cond_id,
                               store->cases[ci].matches[mi].cond_id) == 0) {
                        count += 1;
                    }
                }
            }
            if (count > best_count ||
                (count == best_count && strcmp(store->cases[ci].matches[mi].cond_id, out) < 0)) {
                best_count = count;
                snprintf(out, MAX_WORD, "%s", store->cases[ci].matches[mi].cond_id);
            }
        }
    }
}

static int first_symptom_occurrence(const Store *store, size_t case_index,
                                    int symptom_index, const char *patient) {
    size_t ci = 0;
    for (ci = 0; ci <= case_index; ci += 1) {
        int limit = store->cases[ci].symptom_count;
        int si = 0;
        if (patient != NULL && strcmp(store->cases[ci].patient, patient) != 0) {
            continue;
        }
        if (ci == case_index) {
            limit = symptom_index;
        }
        for (si = 0; si < limit; si += 1) {
            if (strcmp(store->cases[ci].symptoms[si],
                       store->cases[case_index].symptoms[symptom_index]) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

static int case_symptom_count(const Store *store, const char *patient) {
    size_t ci = 0;
    int unique = 0;
    for (ci = 0; ci < store->case_size; ci += 1) {
        int si = 0;
        if (patient != NULL && strcmp(store->cases[ci].patient, patient) != 0) {
            continue;
        }
        for (si = 0; si < store->cases[ci].symptom_count; si += 1) {
            if (first_symptom_occurrence(store, ci, si, patient)) {
                unique += 1;
            }
        }
    }
    return unique;
}

void print_global_stats(const Store *store) {
    int total_severity = 0;
    int total_cost = 0;
    int unique = 0;
    char top_id[MAX_WORD];
    size_t ci = 0;
    for (ci = 0; ci < store->size; ci += 1) {
        Condition *condition = &store->conditions[ci];
        int si = 0;
        total_severity += condition->severity;
        total_cost += condition->cost;
        for (si = 0; si < condition->symptom_count; si += 1) {
            int prior_cond = 0;
            int seen = 0;
            for (prior_cond = 0; prior_cond <= (int)ci; prior_cond += 1) {
                int prior_sym = 0;
                int limit = store->conditions[prior_cond].symptom_count;
                if (prior_cond == (int)ci) {
                    limit = si;
                }
                for (prior_sym = 0; prior_sym < limit; prior_sym += 1) {
                    if (strcmp(store->conditions[prior_cond].symptoms[prior_sym],
                               condition->symptoms[si]) == 0) {
                        seen = 1;
                        break;
                    }
                }
                if (seen) {
                    break;
                }
            }
            if (!seen) {
                unique += 1;
            }
        }
    }
    top_match_id(store, NULL, top_id);
    printf("STATS conditions=%zu symptoms=%d cases=%zu avg_severity=%d avg_cost=%d top_condition=%s\n",
           store->size, unique, store->case_size,
           store->size == 0 ? 0 : total_severity / (int)store->size,
           store->size == 0 ? 0 : total_cost / (int)store->size, top_id);
}

void print_patient_stats(const Store *store, const char *patient) {
    int total_match = 0;
    int match_count = 0;
    int cases = 0;
    char top_id[MAX_WORD];
    size_t ci = 0;
    for (ci = 0; ci < store->case_size; ci += 1) {
        int mi = 0;
        if (strcmp(store->cases[ci].patient, patient) != 0) {
            continue;
        }
        cases += 1;
        for (mi = 0; mi < store->cases[ci].match_count; mi += 1) {
            total_match += store->cases[ci].matches[mi].score;
            match_count += 1;
        }
    }
    top_match_id(store, patient, top_id);
    printf("PSTATS %s cases=%d symptoms=%d avg_match=%d top_condition=%s\n",
           patient, cases, case_symptom_count(store, patient),
           match_count == 0 ? 0 : total_match / match_count, top_id);
}
