#include "common.h"

static bool ranked_before(const Condition *left, const Condition *right) {
    int64_t left_burden = dom_burden(left);
    int64_t right_burden = dom_burden(right);
    if (left_burden != right_burden) {
        return left_burden > right_burden;
    }
    if (left->severity != right->severity) {
        return left->severity > right->severity;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_rank(Condition **records, int count) {
    for (int index = 1; index < count; ++index) {
        Condition *key = records[index];
        int position = index - 1;
        while (position >= 0 && ranked_before(key, records[position])) {
            records[position + 1] = records[position];
            position -= 1;
        }
        records[position + 1] = key;
    }
}

int srch_filter(Condition **records, int count, int64_t min_severity,
                int64_t min_duration, Condition **out) {
    int matches = 0;
    for (int index = 0; index < count; ++index) {
        if (records[index]->severity >= min_severity &&
            records[index]->duration >= min_duration) {
            out[matches] = records[index];
            matches += 1;
        }
    }
    for (int index = 1; index < matches; ++index) {
        Condition *key = out[index];
        int position = index - 1;
        while (position >= 0) {
            Condition *left = out[position];
            bool after = left->severity < key->severity ||
                         (left->severity == key->severity && left->duration < key->duration) ||
                         (left->severity == key->severity && left->duration == key->duration &&
                          strcmp(left->id, key->id) > 0);
            if (!after) {
                break;
            }
            out[position + 1] = left;
            position -= 1;
        }
        out[position + 1] = key;
    }
    return matches;
}

int srch_rank_burden(Condition **records, int count, int top_k, Condition **out) {
    for (int index = 0; index < count; ++index) {
        out[index] = records[index];
    }
    sort_rank(out, count);
    if (top_k < 0) {
        top_k = 0;
    }
    return count < top_k ? count : top_k;
}

void srch_print_filter(const Registry *registry, int64_t min_severity, int64_t min_duration) {
    Condition *records[MAX_CONDITIONS];
    Condition *matches[MAX_CONDITIONS];
    int count = reg_all_sorted(registry, records);
    int matches_count = srch_filter(records, count, min_severity, min_duration, matches);
    printf("OK FILTER count=%d\n", matches_count);
    for (int index = 0; index < matches_count; ++index) {
        const Condition *record = matches[index];
        printf("ITEM id=%s severity=%" PRId64 " duration=%" PRId64 " burden=%" PRId64
               " band=%s\n",
               record->id, record->severity, record->duration, dom_burden(record),
               dom_band(record->severity));
    }
}
