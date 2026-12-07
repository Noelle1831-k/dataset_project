#include "app.h"

void summarize(const Record *records, int n, Stats *stats) {
    stats->count = 0;
    stats->sum_frames = 0;
    stats->mean = 0;
    stats->median = 0;
    stats->low = 0;
    stats->high = 0;
    stats->outliers = 0;
    if (n == 0) {
        return;
    }
    int scores[MAX_RECORDS];
    collect_scores(records, n, scores);
    int i;
    for (i = 1; i < n; i += 1) {
        int held = scores[i];
        int j = i - 1;
        while (j >= 0 && scores[j] > held) {
            scores[j + 1] = scores[j];
            j -= 1;
        }
        scores[j + 1] = held;
    }
    int total_score = 0;
    int total_frames = 0;
    for (i = 0; i < n; i += 1) {
        total_score += records[i].score;
        total_frames += records[i].frames;
    }
    stats->count = n;
    stats->sum_frames = total_frames;
    stats->mean = total_score / n;
    if (n % 2 == 0) {
        stats->median = (scores[n / 2 - 1] + scores[n / 2]) / 2;
    } else {
        stats->median = scores[n / 2];
    }
    stats->low = scores[0];
    stats->high = scores[n - 1];
    for (i = 0; i < n; i += 1) {
        int delta = scores[i] - stats->mean;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > OUTLIER_DELTA) {
            stats->outliers += 1;
        }
    }
}

void format_stats(const Stats *stats, char *out, size_t cap) {
    buf_add(out, cap, "STATS %d %d %d %d %d %d %d", stats->count, stats->sum_frames,
            stats->mean, stats->median, stats->low, stats->high, stats->outliers);
}

void plan_drill(const Record *records, int n, int budget, DrillPlan *plan) {
    Record items[MAX_RECORDS];
    int i;
    for (i = 0; i < n; i += 1) {
        items[i] = records[i];
    }
    for (i = 1; i < n; i += 1) {
        Record held = items[i];
        int j = i - 1;
        while (j >= 0 && items[j].id > held.id) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = held;
    }
    plan->value = 0;
    plan->chosen_count = 0;
    int rows = n + 1;
    int width = budget + 1;
    size_t cells = (size_t)rows * (size_t)width;
    int *values = (int *)calloc(cells, sizeof(int));
    int *counts = (int *)calloc(cells, sizeof(int));
    if (values == NULL || counts == NULL) {
        free(values);
        free(counts);
        return;
    }
    int r;
    for (r = 1; r <= n; r += 1) {
        int cost = items[r - 1].frames / 100 + 1;
        int score = items[r - 1].score;
        int cap;
        for (cap = 0; cap < width; cap += 1) {
            int best_value = values[(r - 1) * width + cap];
            int best_count = counts[(r - 1) * width + cap];
            if (cap >= cost) {
                int cand_value = values[(r - 1) * width + (cap - cost)] + score;
                int cand_count = counts[(r - 1) * width + (cap - cost)] + 1;
                if (cand_value > best_value ||
                    (cand_value == best_value && cand_count < best_count)) {
                    best_value = cand_value;
                    best_count = cand_count;
                }
            }
            values[r * width + cap] = best_value;
            counts[r * width + cap] = best_count;
        }
    }
    plan->value = values[n * width + budget];
    int cap = budget;
    int r2;
    for (r2 = n; r2 >= 1; r2 -= 1) {
        int cost = items[r2 - 1].frames / 100 + 1;
        int score = items[r2 - 1].score;
        if (cap < cost) {
            continue;
        }
        int cand_value = values[(r2 - 1) * width + (cap - cost)] + score;
        int cand_count = counts[(r2 - 1) * width + (cap - cost)] + 1;
        if (cand_value == values[r2 * width + cap] &&
            cand_count == counts[r2 * width + cap]) {
            plan->chosen[plan->chosen_count] = items[r2 - 1].id;
            plan->chosen_count += 1;
            cap -= cost;
        }
    }
    free(values);
    free(counts);
    for (i = 0; i < plan->chosen_count / 2; i += 1) {
        int other = plan->chosen_count - 1 - i;
        int held = plan->chosen[i];
        plan->chosen[i] = plan->chosen[other];
        plan->chosen[other] = held;
    }
}

void format_drill(const DrillPlan *plan, char *out, size_t cap) {
    if (plan->chosen_count == 0) {
        buf_add(out, cap, "DRILL 0 0 -");
        return;
    }
    char ids[512];
    size_t used = 0;
    ids[0] = '\0';
    int i;
    for (i = 0; i < plan->chosen_count; i += 1) {
        int written = snprintf(ids + used, sizeof(ids) - used, "%s%d",
                               (i == 0) ? "" : ",", plan->chosen[i]);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
        if (used >= sizeof(ids)) {
            break;
        }
    }
    buf_add(out, cap, "DRILL %d %d %s", plan->value, plan->chosen_count, ids);
}
