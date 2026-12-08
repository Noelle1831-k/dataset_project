#include "common.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static void sorted_skills(const Sniper *snipers, int count, int *out) {
    for (int index = 0; index < count; ++index) out[index] = snipers[index].skill;
    qsort(out, (size_t)count, sizeof(int), compare_ints);
}

int64_t met_mean(const Sniper *snipers, int count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (int index = 0; index < count; ++index) total += snipers[index].skill;
    return total / count;
}

int met_median(const Sniper *snipers, int count) {
    if (count == 0) return 0;
    int values[MAX_ENTITIES];
    sorted_skills(snipers, count, values);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int met_percentile(const Sniper *snipers, int count, int numerator, int denominator) {
    if (count == 0) return 0;
    int values[MAX_ENTITIES];
    sorted_skills(snipers, count, values);
    int index = ((count - 1) * numerator) / denominator;
    return values[index];
}

void met_summary(const Registry *registry, char out[MAX_LINE_OUT]) {
    int cleared = 0;
    int failed = 0;
    int elite = 0;
    reg_tally(registry, &cleared, &failed);
    for (int index = 0; index < registry->sniper_count; ++index) {
        if (registry->snipers[index].skill >= 80) elite++;
    }
    int attempts = cleared + failed;
    int success = attempts > 0 ? (cleared * 100) / attempts : 0;
    snprintf(out, MAX_LINE_OUT,
             "REPORT budget=%" PRId64 " snipers=%d missions=%d cleared=%d failed=%d "
             "mean_skill=%" PRId64 " median_skill=%d p90_skill=%d elite=%d success_pct=%d",
             registry->budget, registry->sniper_count, registry->mission_count,
             cleared, failed, met_mean(registry->snipers, registry->sniper_count),
             met_median(registry->snipers, registry->sniper_count),
             met_percentile(registry->snipers, registry->sniper_count, 9, 10),
             elite, success);
}

void met_render_sniper(const Sniper *sniper, char out[MAX_LINE_OUT]) {
    snprintf(out, MAX_LINE_OUT,
             "SNIPER id=%s skill=%d stealth=%d weapon=%s status=%s cleared=%d",
             sniper->id, sniper->skill, sniper->stealth,
             sniper->weapon == WEAPON_HEAVY ? "heavy" : "light",
             dom_sniper_status(sniper->status), sniper->cleared);
}

void met_render_mission(const Mission *mission, char out[MAX_LINE_OUT]) {
    snprintf(out, MAX_LINE_OUT,
             "MISSION id=%s threat=%d difficulty=%d reward=%d status=%s sniper=%s",
             mission->id, mission->threat, mission->difficulty, mission->reward,
             dom_mission_status(mission->status), mission->paired ? mission->sniper_id : "-");
}
