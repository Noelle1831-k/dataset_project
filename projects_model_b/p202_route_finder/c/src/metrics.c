#include "common.h"
#include <stdarg.h>

int64_t met_efficiency(const Road *road) {
    return 1000000 / (road->distance * (100 + road->traffic));
}

int64_t met_score(const Road *road, const char *mode) {
    if (strcmp(mode, "quality") == 0) {
        return road->quality;
    }
    if (strcmp(mode, "speed") == 0) {
        return 100 - road->traffic;
    }
    return met_efficiency(road);
}

ReportData met_build(Registry *reg) {
    Road roads[MAX_ROADS];
    int64_t traffic[MAX_ROADS];
    int count = reg_all(reg, roads, MAX_ROADS);
    ReportData data;
    int i;
    int64_t total_quality = 0;
    int64_t top_quality = -1;
    memset(&data, 0, sizeof(data));
    data.roads = count;
    data.nodes = reg_node_count(reg);
    snprintf(data.top, sizeof(data.top), "-");
    for (i = 0; i < count; ++i) {
        data.distance += roads[i].distance;
        total_quality += roads[i].quality;
        traffic[i] = roads[i].traffic;
        if (roads[i].quality > top_quality) {
            top_quality = roads[i].quality;
            snprintf(data.top, sizeof(data.top), "%s", roads[i].id);
        }
    }
    if (count > 0) {
        int median_index = (count - 1) / 2;
        int64_t rank = (9 * (int64_t)count + 9) / 10;
        int j;
        data.avg_quality = total_quality / count;
        for (i = 1; i < count; ++i) {
            int64_t value = traffic[i];
            j = i - 1;
            while (j >= 0 && traffic[j] > value) {
                traffic[j + 1] = traffic[j];
                --j;
            }
            traffic[j + 1] = value;
        }
        data.median_traffic = traffic[median_index];
        data.p90_traffic = traffic[(int)rank - 1];
    }
    return data;
}

void met_render(const ReportData *data, char *buffer, size_t size) {
    snprintf(buffer, size, "OK REPORT roads=%" PRId64 " nodes=%" PRId64
             " distance=%" PRId64 " avg_quality=%" PRId64
             " median_traffic=%" PRId64 " p90_traffic=%" PRId64 " top=%s",
             data->roads, data->nodes, data->distance, data->avg_quality,
             data->median_traffic, data->p90_traffic, data->top);
}

void out_reset(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *format, ...) {
    va_list args;
    int written;
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_start(args, format);
    written = vsnprintf(out->lines[out->count], OUT_LINE_MAX, format, args);
    va_end(args);
    if (written >= 0) {
        ++out->count;
    }
}

void out_error(Output *out, StatusCode status) {
    out_add(out, "ERR %s", lex_status_code(status));
}
