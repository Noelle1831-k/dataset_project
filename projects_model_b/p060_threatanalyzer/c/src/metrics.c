#include "common.h"

void met_print_threat(const DomThreat *threat) {
    printf("THREAT id=%s severity=%" PRId64 " confidence=%" PRId64 " risk=%" PRId64
           " status=%s source=%s category=%s\n", threat->id, threat->severity, threat->confidence,
           dom_risk(threat), threat->status, threat->source, threat->category);
}

void met_print_report(const Registry *reg, const Journal *journal) {
    int64_t risks[REG_MAX];
    int total = reg->count;
    for (int index = 0; index < total; index++) risks[index] = dom_risk(&reg->items[index]);
    for (int index = 1; index < total; index++) {
        int64_t key = risks[index];
        int hole = index;
        while (hole > 0 && risks[hole - 1] > key) {
            risks[hole] = risks[hole - 1];
            hole--;
        }
        risks[hole] = key;
    }
    int64_t sum = 0, alerts = 0, mean = 0, median = 0, p90 = 0, maximum = 0;
    for (int index = 0; index < total; index++) {
        sum += risks[index];
        if (risks[index] >= 900) alerts++;
    }
    if (total > 0) {
        mean = sum / total;
        median = risks[(total - 1) / 2];
        p90 = risks[(9 * total - 1) / 10];
        maximum = risks[total - 1];
    }
    int open = 0, triage = 0, closed = 0;
    for (int index = 0; index < total; index++) {
        if (strcmp(reg->items[index].status, "open") == 0) open++;
        else if (strcmp(reg->items[index].status, "triage") == 0) triage++;
        else closed++;
    }
    printf("REPORT total=%d open=%d triage=%d closed=%d alerts=%" PRId64 " mean_risk=%" PRId64
           " median_risk=%" PRId64 " p90_risk=%" PRId64 " max_risk=%" PRId64 " journal=%d\n",
           total, open, triage, closed, alerts, mean, median, p90, maximum, journal->count);
}

void met_print_rank(int position, const DomThreat *threat, int64_t score) {
    printf("RANK pos=%d id=%s score=%" PRId64 "\n", position, threat->id, score);
}
