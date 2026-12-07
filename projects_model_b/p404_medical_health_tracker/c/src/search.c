#include "common.h"

static int compare_value_asc(const void *left, const void *right) {
    const ValueUser *a = (const ValueUser *)left;
    const ValueUser *b = (const ValueUser *)right;
    if (a->value != b->value) {
        return a->value < b->value ? -1 : 1;
    }
    return strcmp(a->user->id, b->user->id);
}

static int compare_value_desc(const void *left, const void *right) {
    const ValueUser *a = (const ValueUser *)left;
    const ValueUser *b = (const ValueUser *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->user->id, b->user->id);
}

static int compare_rank(const void *left, const void *right) {
    const ValueUser *a = (const ValueUser *)left;
    const ValueUser *b = (const ValueUser *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->user->id, b->user->id);
}

static int collect_latest(const Registry *registry, MetricId metric,
                          ValueUser *pairs) {
    const User *ordered[P404_MAX_USERS];
    int count = reg_collect_sorted(registry, ordered, P404_MAX_USERS);
    int found = 0;
    for (int index = 0; index < count; ++index) {
        Record *record = dom_latest_record((User *)ordered[index], metric);
        if (record != NULL) {
            pairs[found].value = record->value;
            pairs[found].user = ordered[index];
            found += 1;
        }
    }
    return found;
}

void srch_filter(const Registry *registry, MetricId metric, int64_t low,
                 int64_t high, const char *order, OutBuf *out) {
    ValueUser candidates[P404_MAX_USERS];
    int count = collect_latest(registry, metric, candidates);
    int matches = 0;
    for (int index = 0; index < count; ++index) {
        if (candidates[index].value >= low && candidates[index].value <= high) {
            candidates[matches] = candidates[index];
            matches += 1;
        }
    }
    if (matches == 0) {
        ob_append(out, "EMPTY FILTER\n");
        return;
    }
    qsort((void *)candidates, (size_t)matches, sizeof(ValueUser),
          strcmp(order, "desc") == 0 ? compare_value_desc : compare_value_asc);
    for (int index = 0; index < matches; ++index) {
        char buffer[256];
        snprintf(buffer, sizeof(buffer),
                 "FILTER id=%s name=%s metric=%s value=%" PRId64 "\n",
                 candidates[index].user->id, candidates[index].user->name,
                 dom_metric_name(metric), candidates[index].value);
        ob_append(out, buffer);
    }
}

void srch_leaderboard(const Registry *registry, MetricId metric, int top,
                      OutBuf *out) {
    const User *ordered[P404_MAX_USERS];
    ValueUser scored[P404_MAX_USERS];
    int count = reg_collect_sorted(registry, ordered, P404_MAX_USERS);
    int eligible = 0;
    for (int index = 0; index < count; ++index) {
        bool present = false;
        for (int record = 0; record < ordered[index]->nrecords; ++record) {
            if (ordered[index]->records[record].metric == metric) {
                present = true;
                break;
            }
        }
        if (present) {
            scored[eligible].value = met_average(ordered[index], metric);
            scored[eligible].user = ordered[index];
            eligible += 1;
        }
    }
    if (eligible == 0) {
        ob_append(out, "EMPTY LEADERBOARD\n");
        return;
    }
    qsort((void *)scored, (size_t)eligible, sizeof(ValueUser), compare_rank);
    int limit = top < eligible ? top : eligible;
    for (int index = 0; index < limit; ++index) {
        met_format_rank(index + 1, scored[index].user, scored[index].value, out);
    }
}
