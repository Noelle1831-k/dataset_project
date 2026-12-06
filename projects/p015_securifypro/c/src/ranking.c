#include "app.h"

static int compare_ranked(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->record.severity != b->record.severity) {
        return b->record.severity - a->record.severity;
    }
    if (a->record.id < b->record.id) {
        return -1;
    }
    if (a->record.id > b->record.id) {
        return 1;
    }
    return 0;
}

static int compare_record_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static int compare_int_asc(const void *left, const void *right) {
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

int risk_score(const Record *record, const SourceCounts *occurrences) {
    int base = record->severity * category_weight(record->category);
    int repeat = source_count_get(occurrences, record->source) * 7;
    return base + repeat + record->id % 5;
}

int ranked_records(const Record *records, int count, const SourceCounts *occurrences,
                   int limit, Ranked **out) {
    Ranked *ranked = NULL;
    int index = 0;
    if (count == 0) {
        *out = NULL;
        return 0;
    }
    ranked = (Ranked *)malloc((size_t)count * sizeof(Ranked));
    if (ranked == NULL) {
        *out = NULL;
        return 0;
    }
    while (index < count) {
        ranked[index].record = records[index];
        ranked[index].score = risk_score(&records[index], occurrences);
        index += 1;
    }
    qsort(ranked, (size_t)count, sizeof(Ranked), compare_ranked);
    if (limit < count) {
        count = limit;
    }
    *out = ranked;
    return count;
}

Plan plan_response(const Record *records, int count, const SourceCounts *occurrences,
                   int capacity) {
    Plan plan;
    Record *items = NULL;
    int *dp = NULL;
    bool *take = NULL;
    int cells = count * (capacity + 1);
    int index = 0;
    memset(&plan, 0, sizeof(plan));
    if (count == 0) {
        return plan;
    }
    items = (Record *)malloc((size_t)count * sizeof(Record));
    dp = (int *)calloc((size_t)(capacity + 1), sizeof(int));
    take = (bool *)calloc((size_t)cells, sizeof(bool));
    if (items == NULL || dp == NULL || take == NULL) {
        free(items);
        free(dp);
        free(take);
        return plan;
    }
    while (index < count) {
        items[index] = records[index];
        index += 1;
    }
    qsort(items, (size_t)count, sizeof(Record), compare_record_id);
    for (index = 0; index < count; index += 1) {
        int cost = (items[index].severity + 9) / 10;
        int value = risk_score(&items[index], occurrences);
        int current = capacity;
        while (current >= cost) {
            int candidate = dp[current - cost] + value;
            if (candidate > dp[current]) {
                dp[current] = candidate;
                take[index * (capacity + 1) + current] = true;
            }
            current -= 1;
        }
    }
    plan.value = dp[capacity];
    plan.chosen = (int *)malloc((size_t)count * sizeof(int));
    if (plan.chosen != NULL) {
        int cursor = capacity;
        index = count - 1;
        while (index >= 0) {
            if (take[index * (capacity + 1) + cursor]) {
                plan.chosen[plan.chosen_count] = items[index].id;
                plan.chosen_count += 1;
                cursor -= (items[index].severity + 9) / 10;
            }
            index -= 1;
        }
        qsort(plan.chosen, (size_t)plan.chosen_count, sizeof(int), compare_int_asc);
        for (index = 0; index < plan.chosen_count; index += 1) {
            int item = 0;
            while (item < count) {
                if (items[item].id == plan.chosen[index]) {
                    plan.cost += (items[item].severity + 9) / 10;
                    break;
                }
                item += 1;
            }
        }
    }
    free(items);
    free(dp);
    free(take);
    return plan;
}
