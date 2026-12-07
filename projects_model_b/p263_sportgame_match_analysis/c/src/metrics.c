#include "common.h"

typedef struct {
    char sport[MAX_TOKEN_LEN + 1];
    int64_t count;
    int64_t recorded;
    int64_t total;
} SportBucket;

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_median(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int64_t met_p90(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    int64_t index = ((int64_t)count * 90 + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

void met_summary(const Registry *reg, MetStats *out) {
    memset(out, 0, sizeof(MetStats));
    for (size_t i = 0; i < reg->count; i++) {
        if (reg->items[i].recorded) {
            out->scores[out->count++] = dom_score(&reg->items[i]);
        }
    }
    for (int i = 0; i < out->count; i++) {
        out->total += out->scores[i];
    }
    if (out->count > 0) {
        out->mean = out->total / out->count;
        out->median = met_median(out->scores, out->count);
        out->p90 = met_p90(out->scores, out->count);
        out->maximum = out->scores[0];
        out->minimum = out->scores[0];
        for (int i = 1; i < out->count; i++) {
            if (out->scores[i] > out->maximum) {
                out->maximum = out->scores[i];
            }
            if (out->scores[i] < out->minimum) {
                out->minimum = out->scores[i];
            }
        }
    }
    for (int i = 0; i < out->count; i++) {
        if (out->scores[i] > out->mean && out->scores[i] * 100 >= out->mean * 175) {
            out->outliers++;
        }
    }
}

static int count_sports(const Registry *reg) {
    char seen[MAX_SPORTS][MAX_TOKEN_LEN + 1];
    int total = 0;
    for (size_t i = 0; i < reg->count; i++) {
        bool found = false;
        for (int j = 0; j < total; j++) {
            if (strcmp(seen[j], reg->items[i].sport) == 0) {
                found = true;
                break;
            }
        }
        if (!found && total < MAX_SPORTS) {
            snprintf(seen[total], sizeof(seen[total]), "%s", reg->items[i].sport);
            total++;
        }
    }
    return total;
}

static int gather_sports(const Registry *reg, SportBucket *buckets) {
    int total = 0;
    for (size_t i = 0; i < reg->count; i++) {
        const Match *match = &reg->items[i];
        int slot = -1;
        for (int j = 0; j < total; j++) {
            if (strcmp(buckets[j].sport, match->sport) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0 && total < MAX_SPORTS) {
            slot = total++;
            memset(&buckets[slot], 0, sizeof(SportBucket));
            snprintf(buckets[slot].sport, sizeof(buckets[slot].sport), "%s", match->sport);
        }
        if (slot >= 0) {
            buckets[slot].count++;
            if (match->recorded) {
                buckets[slot].recorded++;
                buckets[slot].total += dom_score(match);
            }
        }
    }
    for (int i = 1; i < total; i++) {
        SportBucket current = buckets[i];
        int j = i - 1;
        while (j >= 0 && strcmp(buckets[j].sport, current.sport) > 0) {
            buckets[j + 1] = buckets[j];
            j--;
        }
        buckets[j + 1] = current;
    }
    return total;
}

static void append_rollup(Result *out, const Registry *reg) {
    SportBucket buckets[MAX_SPORTS];
    int total = gather_sports(reg, buckets);
    for (int i = 0; i < total; i++) {
        int64_t mean = buckets[i].recorded > 0
                           ? buckets[i].total / buckets[i].recorded
                           : 0;
        res_line(out, "SPORT %s count=%" PRId64 " recorded=%" PRId64
                 " mean=%" PRId64, buckets[i].sport, buckets[i].count,
                 buckets[i].recorded, mean);
    }
}

void met_report_all(Result *out, const Registry *reg) {
    MetStats stats;
    met_summary(reg, &stats);
    res_line(out, "OK STATS count=%d recorded=%d pending=%d",
             reg_count(reg), reg_recorded_count(reg), reg_pending_count(reg));
    res_line(out, "TOTAL_SCORE %" PRId64, stats.total);
    res_line(out, "MEAN %" PRId64, stats.mean);
    res_line(out, "MEDIAN %" PRId64, stats.median);
    res_line(out, "P90 %" PRId64, stats.p90);
    res_line(out, "MAX %" PRId64, stats.maximum);
    res_line(out, "MIN %" PRId64, stats.minimum);
    res_line(out, "OUTLIERS %" PRId64, stats.outliers);
    res_line(out, "SPORTS %d", count_sports(reg));
    append_rollup(out, reg);
}

void met_report_match(Result *out, const Registry *reg, const Match *match) {
    int64_t score = dom_score(match);
    char goals[24];
    char assists[24];
    char minutes[24];
    dom_render_metric(match, FIELD_GOALS, goals, sizeof(goals));
    dom_render_metric(match, FIELD_ASSISTS, assists, sizeof(assists));
    dom_render_metric(match, FIELD_MINUTES, minutes, sizeof(minutes));
    res_line(out, "OK REPORT %s", match->id);
    res_line(out, "SPORT %s", match->sport);
    res_line(out, "TEAMS %s vs %s", match->home, match->away);
    res_line(out, "STATUS %s", dom_status(match));
    res_line(out, "METRICS goals=%s assists=%s minutes=%s", goals, assists, minutes);
    res_line(out, "SCORE %" PRId64, score);
    if (!match->recorded) {
        res_line(out, "RANK -/%d", reg_recorded_count(reg));
        res_line(out, "PERCENTILE 0");
    } else {
        int64_t total = 0;
        int64_t rank = 1;
        int64_t lower = 0;
        for (size_t i = 0; i < reg->count; i++) {
            if (!reg->items[i].recorded) {
                continue;
            }
            total++;
            int64_t peer = dom_score(&reg->items[i]);
            if (peer > score) {
                rank++;
            }
            if (peer < score) {
                lower++;
            }
        }
        int64_t band = total > 1 ? (10000 * lower) / (total - 1) : 10000;
        res_line(out, "RANK %" PRId64 "/%" PRId64, rank, total);
        res_line(out, "PERCENTILE %" PRId64, band);
    }
    res_line(out, "VERDICT %s", dom_verdict(score, match->recorded));
}
