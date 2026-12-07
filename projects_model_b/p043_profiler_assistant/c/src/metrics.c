#include "common.h"

bool met_add(Output *out, const char *format, ...) {
    if (out->count >= OUT_MAX_LINES) {
        return false;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_LINE_SIZE, format, args);
    va_end(args);
    out->count += 1;
    return true;
}

static int met_number_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int64_t met_mean(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) {
        total += values[index];
    }
    return (total + (int64_t)(count / 2)) / (int64_t)count;
}

static int64_t met_median(int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), met_number_compare);
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t met_percentile(int64_t *values, size_t count, int percent) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), met_number_compare);
    int64_t rank = ((int64_t)percent * (int64_t)count + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > (int64_t)count - 1) {
        index = (int64_t)count - 1;
    }
    return values[index];
}

static int64_t met_outliers(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t *copy = malloc(count * sizeof(int64_t));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    int64_t q25 = met_percentile(copy, count, 25);
    int64_t q75 = met_percentile(copy, count, 75);
    int64_t fence = q75 + 2 * (q75 - q25);
    int64_t outliers = 0;
    for (size_t index = 0; index < count; ++index) {
        if (values[index] > fence) {
            outliers += 1;
        }
    }
    free(copy);
    return outliers;
}

void met_profile_report(const Profile *profile, const Registry *registry, Output *out) {
    size_t count = 0;
    Profile *records = reg_sorted(registry, &count);
    size_t rank = 1;
    for (size_t index = 0; index < count; ++index) {
        int64_t left = dom_hotspot(&records[index]);
        int64_t right = dom_hotspot(profile);
        if (left > right || (left == right && strcmp(records[index].id, profile->id) < 0)) {
            rank += 1;
        }
    }
    met_add(out, "OK REPORT id=%s", profile->id);
    met_add(out, "PROFILE id=%s cpu=%" PRId64 " mem=%" PRId64 " io=%" PRId64
                " calls=%" PRId64 " total=%" PRId64 " hotspot=%" PRId64,
            profile->id, profile->cpu, profile->mem, profile->io, profile->calls,
            dom_total(profile), dom_hotspot(profile));
    met_add(out, "POSITION id=%s rank=%zu of=%zu", profile->id, rank, count);
    free(records);
}

void met_aggregate_report(const Registry *registry, Output *out) {
    size_t count = reg_count(registry);
    met_add(out, "OK REPORT count=%zu", count);
    if (count == 0) {
        return;
    }
    const char *names[] = {"cpu", "mem", "io", "calls"};
    char summary[OUT_LINE_SIZE];
    int used = snprintf(summary, sizeof(summary), "SUMMARY");
    for (size_t name_index = 0; name_index < 4; ++name_index) {
        int64_t *values = malloc(count * sizeof(int64_t));
        if (values == NULL) {
            return;
        }
        for (size_t index = 0; index < count; ++index) {
            values[index] = dom_metric(&registry->items[index], names[name_index]);
        }
        int64_t average = met_mean(values, count);
        int64_t middle = met_median(values, count);
        int64_t ninety = met_percentile(values, count, 90);
        used += snprintf(summary + used, sizeof(summary) - (size_t)used,
                         " %s_mean=%" PRId64 " %s_median=%" PRId64
                         " %s_p90=%" PRId64, names[name_index], average,
                         names[name_index], middle, names[name_index], ninety);
        free(values);
    }
    int64_t *cpu_values = malloc(count * sizeof(int64_t));
    if (cpu_values == NULL) {
        return;
    }
    for (size_t index = 0; index < count; ++index) {
        cpu_values[index] = registry->items[index].cpu;
    }
    used += snprintf(summary + used, sizeof(summary) - (size_t)used,
                     " outliers=%" PRId64, met_outliers(cpu_values, count));
    free(cpu_values);
    (void)used;
    met_add(out, "%s", summary);
}
