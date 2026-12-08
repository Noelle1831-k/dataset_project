#include "common.h"

static void sort_values(int64_t *values, size_t count) {
    size_t index = 1;
    for (; index < count; index += 1) {
        int64_t value = values[index];
        size_t position = index;
        while (position > 0 && value < values[position - 1]) {
            values[position] = values[position - 1];
            position -= 1;
        }
        values[position] = value;
    }
}

int64_t met_mean(const int64_t *values, size_t count) {
    int64_t total = 0;
    size_t index = 0;
    if (count == 0) {
        return 0;
    }
    for (; index < count; index += 1) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, size_t count) {
    int64_t *ordered = NULL;
    int64_t result = 0;
    size_t middle = 0;
    if (count == 0) {
        return 0;
    }
    ordered = (int64_t *)malloc(count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, count * sizeof(int64_t));
    sort_values(ordered, count);
    middle = count / 2;
    if (count % 2 == 1) {
        result = ordered[middle];
    } else {
        result = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *values, size_t count, int64_t pct) {
    int64_t *ordered = NULL;
    int64_t rank = 0;
    int64_t index = 0;
    int64_t result = 0;
    if (count == 0) {
        return 0;
    }
    ordered = (int64_t *)malloc(count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, count * sizeof(int64_t));
    sort_values(ordered, count);
    rank = (pct * (int64_t)count + 99) / 100;
    index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= (int64_t)count) {
        index = (int64_t)count - 1;
    }
    result = ordered[index];
    free(ordered);
    return result;
}

bool met_format_camera(const Camera *camera, char *buffer, size_t capacity) {
    int written = snprintf(
        buffer, capacity,
        "CAM id=%s zone=%s status=%s priority=%d risk=%" PRId64
        " events=%" PRId64 " alerts=%" PRId64,
        camera->id, camera->zone, dom_status_text(camera->status),
        camera->priority, dom_risk(camera), camera->events, camera->alerts);
    return written >= 0 && (size_t)written < capacity;
}

bool met_format_report(const Registry *registry, char *buffer,
                       size_t capacity) {
    StateCounts counts = reg_state_counts(registry);
    int64_t *values = NULL;
    int64_t high_risk = 0;
    size_t index = 0;
    int written = 0;
    if (registry->count > 0) {
        values = (int64_t *)malloc(registry->count * sizeof(int64_t));
        if (values == NULL) {
            return false;
        }
    }
    for (; index < registry->count; index += 1) {
        values[index] = dom_risk(&registry->items[index]);
        if (values[index] >= SC_ALERT_LEVEL) {
            high_risk += 1;
        }
    }
    written = snprintf(
        buffer, capacity,
        "REPORT cameras=%zu online=%" PRId64 " offline=%" PRId64
        " tampered=%" PRId64 " events=%" PRId64 " alerts=%" PRId64
        " meanrisk=%" PRId64 " medianrisk=%" PRId64
        " p90risk=%" PRId64 " highrisk=%" PRId64,
        registry->count, counts.online, counts.offline, counts.tampered,
        registry->total_events, registry->total_alerts,
        met_mean(values, registry->count),
        met_median(values, registry->count),
        met_percentile(values, registry->count, 90), high_risk);
    free(values);
    return written >= 0 && (size_t)written < capacity;
}

void out_reset(OutBuf *out) {
    out->count = 0;
}

void out_add(OutBuf *out, const char *format, ...) {
    va_list args;
    int written = 0;
    if (out->count >= SC_MAX_OUTPUT) {
        return;
    }
    va_start(args, format);
    written = vsnprintf(out->lines[out->count], SC_LINE_SIZE, format, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    out->count += 1;
}
