#include "app.h"

int overlap_count(char **left, int left_count, char **right, int right_count) {
    int total = 0;
    int i = 0;
    int j = 0;
    for (i = 0; i < left_count; i += 1) {
        for (j = 0; j < right_count; j += 1) {
            if (strcmp(left[i], right[j]) == 0) {
                total += 1;
                break;
            }
        }
    }
    return total;
}

int score_sets(char **case_symptoms, int case_count, const Condition *condition,
               int *overlap) {
    int union_size = 0;
    *overlap = 0;
    for (int i = 0; i < case_count; i += 1) {
        for (int j = 0; j < condition->symptom_count; j += 1) {
            if (strcmp(case_symptoms[i], condition->symptoms[j]) == 0) {
                *overlap += 1;
                break;
            }
        }
    }
    union_size = case_count + condition->symptom_count - *overlap;
    if (*overlap == 0 || union_size == 0) {
        return 0;
    }
    return (10000 * *overlap) / union_size;
}

static int compare_ranked(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->match != b->match) {
        return b->match - a->match;
    }
    if (a->condition->severity != b->condition->severity) {
        return b->condition->severity - a->condition->severity;
    }
    if (a->condition->cost != b->condition->cost) {
        return a->condition->cost - b->condition->cost;
    }
    return strcmp(a->condition->cond_id, b->condition->cond_id);
}

int rank_conditions(const Store *store, char **symptoms, int symptom_count,
                    Ranked *out) {
    Ranked *all = NULL;
    size_t count = 0;
    size_t index = 0;
    size_t limit = 0;
    if (store->size == 0) {
        return 0;
    }
    all = malloc(store->size * sizeof(Ranked));
    if (all == NULL) {
        return 0;
    }
    for (index = 0; index < store->size; index += 1) {
        int overlap = 0;
        int score = score_sets(symptoms, symptom_count, &store->conditions[index], &overlap);
        if (overlap == 0) {
            continue;
        }
        all[count].condition = &store->conditions[index];
        all[count].match = score;
        count += 1;
    }
    qsort(all, count, sizeof(Ranked), compare_ranked);
    limit = count > MAX_CANDIDATES ? MAX_CANDIDATES : count;
    for (index = 0; index < limit; index += 1) {
        out[index] = all[index];
    }
    free(all);
    return (int)limit;
}
