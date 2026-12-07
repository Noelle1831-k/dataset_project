#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

static int64_t metric_value(const Snippet *snippet, const char *metric) {
    if (strcmp(metric, "loc") == 0) return snippet->loc;
    if (strcmp(metric, "cyclo") == 0) return snippet->cyclo;
    if (strcmp(metric, "depth") == 0) return snippet->depth;
    if (strcmp(metric, "dup") == 0) return snippet->dup;
    return snippet->risk;
}

void met_emit_filter(const Snippet *items, int count) {
    printf("FILTER count=%d\n", count);
    for (int i = 0; i < count; ++i) {
        const Snippet *item = &items[i];
        printf("SNIPPET id=%s lang=%s loc=%" PRId64 " cyclo=%" PRId64
               " depth=%" PRId64 " dup=%" PRId64 " risk=%" PRId64
               " grade=%s\n", item->id, item->lang, item->loc, item->cyclo,
               item->depth, item->dup, item->risk, item->grade);
    }
}

void met_emit_leaderboard(const Snippet *items, int count,
                          const LeaderSpec *spec) {
    printf("LEADERBOARD metric=%s top=%" PRId64 " order=%s count=%d\n",
           spec->metric, spec->top, spec->order, count);
    for (int i = 0; i < count; ++i) {
        const Snippet *item = &items[i];
        printf("RANK rank=%d id=%s value=%" PRId64 " risk=%" PRId64
               " grade=%s\n", i + 1, item->id,
               metric_value(item, spec->metric), item->risk, item->grade);
    }
}

int64_t met_median(int64_t *values, int count) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_p90(int64_t *values, int count) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t rank = (90 * (int64_t)count + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) index = 0;
    return values[index];
}

void met_emit_report(const Snippet *items, int count) {
    int64_t loc_total = 0, cyclo_total = 0, depth_total = 0, dup_total = 0;
    int64_t risk_total = 0, peak = 0;
    int low = 0, medium = 0, high = 0, critical = 0;
    int64_t risks[MAX_SNIPPETS];
    for (int i = 0; i < count; ++i) {
        const Snippet *item = &items[i];
        loc_total += item->loc;
        cyclo_total += item->cyclo;
        depth_total += item->depth;
        dup_total += item->dup;
        risk_total += item->risk;
        risks[i] = item->risk;
        if (item->risk > peak) peak = item->risk;
        if (strcmp(item->grade, "CRITICAL") == 0) critical += 1;
        else if (strcmp(item->grade, "HIGH") == 0) high += 1;
        else if (strcmp(item->grade, "MEDIUM") == 0) medium += 1;
        else low += 1;
    }
    int64_t average = count == 0 ? 0 : risk_total / count;
    printf("REPORT count=%d loc_total=%" PRId64 " cyclo_total=%" PRId64
           " depth_total=%" PRId64 " dup_total=%" PRId64 " risk_avg=%" PRId64
           " risk_median=%" PRId64 " risk_p90=%" PRId64 " max_risk=%" PRId64
           " critical=%d high=%d medium=%d low=%d\n",
           count, loc_total, cyclo_total, depth_total, dup_total, average,
           met_median(risks, count), met_p90(risks, count), peak,
           critical, high, medium, low);
    if (count == 0) {
        printf("TOP id=none risk=0 grade=NONE\n");
        return;
    }
    int hotspot = 0;
    for (int i = 1; i < count; ++i) {
        if (items[i].risk > items[hotspot].risk ||
            (items[i].risk == items[hotspot].risk &&
             strcmp(items[i].id, items[hotspot].id) < 0)) {
            hotspot = i;
        }
    }
    printf("TOP id=%s risk=%" PRId64 " grade=%s\n", items[hotspot].id,
           items[hotspot].risk, items[hotspot].grade);
}
