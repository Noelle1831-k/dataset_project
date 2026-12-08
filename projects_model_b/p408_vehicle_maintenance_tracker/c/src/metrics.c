#include "common.h"

static void sort_costs(int64_t *values, int count) {
    for (int index = 1; index < count; ++index) {
        int64_t key = values[index];
        int position = index;
        while (position > 0 && values[position - 1] > key) {
            values[position] = values[position - 1];
            position -= 1;
        }
        values[position] = key;
    }
}

int64_t met_total(const int64_t *costs, int count) {
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += costs[index];
    }
    return total;
}

int64_t met_average(const int64_t *costs, int count) {
    if (count == 0) {
        return 0;
    }
    return met_total(costs, count) / (int64_t)count;
}

int64_t met_median(const int64_t *costs, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t ordered[MAX_VEHICLES * MAX_RECORDS];
    for (int index = 0; index < count; ++index) {
        ordered[index] = costs[index];
    }
    sort_costs(ordered, count);
    return ordered[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *costs, int count, int percent) {
    if (count == 0) {
        return 0;
    }
    int64_t ordered[MAX_VEHICLES * MAX_RECORDS];
    for (int index = 0; index < count; ++index) {
        ordered[index] = costs[index];
    }
    sort_costs(ordered, count);
    int64_t rank = ((int64_t)percent * (int64_t)count + 99) / 100;
    int index = rank > 0 ? (int)(rank - 1) : 0;
    return ordered[index];
}

void met_summary(const int64_t *costs, int count, int vehicle_count, MetricsSummary *out) {
    out->vehicles = vehicle_count;
    out->services = count;
    out->cost = met_total(costs, count);
    out->avg = met_average(costs, count);
    out->median = met_median(costs, count);
    out->p90 = met_percentile(costs, count, 90);
}

void met_format_summary(const MetricsSummary *summary, char *out, size_t out_size) {
    snprintf(out, out_size,
             "REPORT vehicles=%d services=%d cost=%lld avg=%lld median=%lld p90=%lld",
             summary->vehicles, summary->services, (long long)summary->cost,
             (long long)summary->avg, (long long)summary->median,
             (long long)summary->p90);
}

void met_format_rank(int position, const RankRow *row, char *out, size_t out_size) {
    snprintf(out, out_size, "RANK %d id=%s services=%d cost=%lld", position, row->id,
             row->services, (long long)row->cost);
}
