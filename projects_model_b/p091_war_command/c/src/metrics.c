/* Statistical aggregation with integer medians, p90, and report formatting. */
#include "common.h"

static long long met_median(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static long long met_percentile(const long long *values, int count, int percent) {
    int index;
    if (count == 0) {
        return 0;
    }
    index = (int)(((long long)(count - 1) * percent) / 100);
    return values[index];
}

void met_render(const World *world, const Registry *reg, char *out, size_t cap) {
    long long values[SELECT_MAX];
    long long total = 0;
    long long mean;
    int count = 0;
    for (int index = 0; index < reg_count(reg); index += 1) {
        values[count] = reg_at((Registry *)reg, index)->power;
        count += 1;
    }
    for (int index = 1; index < count; index += 1) {
        long long item = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > item) {
            values[position + 1] = values[position];
            position -= 1;
        }
        values[position + 1] = item;
    }
    total = reg_total_power(reg);
    mean = count > 0 ? total / count : 0;
    snprintf(out, cap,
             "OK REPORT units=%d power_total=%lld power_mean=%lld "
             "power_median=%lld power_p90=%lld power_max=%lld "
             "upkeep_total=%lld supply_left=%lld tick=%lld "
             "garrison=%lld marching=%lld fortified=%lld engaged=%lld",
             count, total, mean, met_median(values, count),
             met_percentile(values, count, 90),
             count > 0 ? values[count - 1] : 0,
             reg_total_upkeep(reg), world->supply - reg_total_upkeep(reg),
             world->tick, reg_count_status(reg, POST_GARRISON),
             reg_count_status(reg, POST_MARCHING),
             reg_count_status(reg, POST_FORTIFIED),
             reg_count_status(reg, POST_ENGAGED));
}
