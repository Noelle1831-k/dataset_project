#include "app.h"

const char *grade_for(ll elapsed) {
    if (elapsed < 10000) {
        return "FAST";
    }
    if (elapsed < 60000) {
        return "NORMAL";
    }
    if (elapsed < 300000) {
        return "SLOW";
    }
    return "EXTREME";
}

void metrics_for(const Item *item, Metrics *metrics) {
    metrics->compile_ms = item->loc * item->complexity / 50 + item->modules * 180 + 400;
    metrics->link_ms = item->modules * 220 + (item->loc / 100) * 30 + 150;
    metrics->test_ms = item->loc * item->complexity / 120 + item->modules * 70 + 200;
    metrics->raw = metrics->compile_ms + metrics->link_ms + metrics->test_ms;
    metrics->elapsed = (metrics->raw + item->team - 1) / item->team;
    strncpy(metrics->grade, grade_for(metrics->elapsed), sizeof(metrics->grade) - 1);
    metrics->grade[sizeof(metrics->grade) - 1] = '\0';
}

void cmd_est(Store *store, char *args[], int nargs, char *out, int cap) {
    if (nargs != 1 || !valid_id(args[0])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    Item *item = find_item(store, args[0]);
    if (item == NULL) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    Metrics metric;
    metrics_for(item, &metric);
    snprintf(out, (size_t)cap, "OK EST %s %lld %lld %lld %lld %lld %s", item->id,
             metric.compile_ms, metric.link_ms, metric.test_ms, metric.raw,
             metric.elapsed, metric.grade);
}

static int compare_ll(const void *left, const void *right) {
    ll a = *(const ll *)left;
    ll b = *(const ll *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

ll median_of(const ll *values, int count) {
    if (count == 0) {
        return 0;
    }
    ll ordered[MAX_ITEMS];
    int index = 0;
    while (index < count) {
        ordered[index] = values[index];
        index++;
    }
    qsort(ordered, (size_t)count, sizeof(ll), compare_ll);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

void cmd_stats(Store *store, char *args[], int nargs, char *out, int cap) {
    if (nargs != 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    ll values[MAX_ITEMS];
    int fast = 0;
    int normal = 0;
    int slow = 0;
    int extreme = 0;
    int count = 0;
    while (count < store->count) {
        Metrics metric;
        metrics_for(&store->items[count], &metric);
        values[count] = metric.elapsed;
        if (strcmp(metric.grade, "FAST") == 0) {
            fast++;
        } else if (strcmp(metric.grade, "NORMAL") == 0) {
            normal++;
        } else if (strcmp(metric.grade, "SLOW") == 0) {
            slow++;
        } else {
            extreme++;
        }
        count++;
    }
    if (count == 0) {
        snprintf(out, (size_t)cap, "OK STATS 0 0 0 0 0 0 0 0 0 0");
        return;
    }
    ll total = 0;
    ll low = values[0];
    ll high = values[0];
    int index = 0;
    while (index < count) {
        total += values[index];
        if (values[index] < low) {
            low = values[index];
        }
        if (values[index] > high) {
            high = values[index];
        }
        index++;
    }
    ll mean = total / (ll)count;
    ll median = median_of(values, count);
    snprintf(out, (size_t)cap, "OK STATS %d %lld %lld %lld %lld %lld %d %d %d %d",
             count, total, mean, median, low, high, fast, normal, slow, extreme);
}
