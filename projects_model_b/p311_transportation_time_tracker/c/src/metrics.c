#include "common.h"

void met_format_trip(const Trip *trip, char *buffer, size_t cap) {
    char actual[16];
    if (trip->actual_min < 0) {
        snprintf(actual, sizeof(actual), "NA");
    } else {
        snprintf(actual, sizeof(actual), "%" PRId64, trip->actual_min);
    }
    snprintf(buffer, cap,
        "TRIP id=%s mode=%s status=%s distance_m=%" PRId64 " base_min=%" PRId64
        " traffic_bps=%" PRId64 " wait_min=%" PRId64 " estimate_min=%" PRId64
        " actual_min=%s",
        trip->tid, trip->mode, dom_status_name(trip->status), trip->distance_m,
        trip->base_min, trip->traffic_bps, trip->wait_min, trip->estimate_min,
        actual);
}

void met_report_line(const Registry *registry, char *buffer, size_t cap) {
    int64_t total_distance = 0;
    int64_t total_estimate = 0;
    int64_t total_actual = 0;
    int64_t late = 0;
    int counts[3];
    int64_t total = registry->count;
    for (int i = 0; i < registry->count; ++i) {
        const Trip *trip = &registry->items[i];
        total_distance += trip->distance_m;
        total_estimate += trip->estimate_min;
        if (trip->status == 2) {
            total_actual += trip->actual_min;
            if (dom_is_late(trip)) {
                late += 1;
            }
        }
    }
    reg_status_counts(registry, counts);
    int64_t avg_distance = total > 0 ? total_distance / total : 0;
    int64_t avg_estimate = total > 0 ? total_estimate / total : 0;
    int64_t avg_actual = counts[2] > 0 ? total_actual / counts[2] : 0;
    snprintf(buffer, cap,
        "REPORT trips=%" PRId64 " planned=%d active=%d done=%d"
        " total_distance_m=%" PRId64 " avg_distance_m=%" PRId64
        " total_estimate_min=%" PRId64 " avg_estimate_min=%" PRId64
        " total_actual_min=%" PRId64 " avg_actual_min=%" PRId64
        " late=%" PRId64,
        total, counts[0], counts[1], counts[2], total_distance, avg_distance,
        total_estimate, avg_estimate, total_actual, avg_actual, late);
}
