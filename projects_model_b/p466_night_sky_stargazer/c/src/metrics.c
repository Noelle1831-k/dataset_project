#include "common.h"

void met_format(const Celestial *object, char *out, size_t cap) {
    snprintf(out, cap, "OBJ %s %s %" PRId64 " %" PRId64 " %" PRId64 " %s",
             object->id, object->kind, object->magnitude,
             object->ra, object->dec, object->constellation);
}

static int met_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_report(const Registry *registry, char *out, size_t cap) {
    int64_t magnitudes[MAX_OBJECTS];
    int64_t total = 0, mean, median = 0;
    int counts[KIND_COUNT];
    int i, count = registry->count;
    for (i = 0; i < count; i++) {
        magnitudes[i] = registry->items[i].magnitude;
        total += magnitudes[i];
    }
    qsort(magnitudes, (size_t)count, sizeof(magnitudes[0]), met_compare);
    mean = count == 0 ? 0 : total / count;
    if (count > 0 && count % 2 == 1) {
        median = magnitudes[count / 2];
    } else if (count > 0) {
        median = (magnitudes[count / 2 - 1] + magnitudes[count / 2]) / 2;
    }
    reg_kind_counts(registry, counts);
    snprintf(out, cap,
             "REPORT count=%d star=%d planet=%d galaxy=%d nebula=%d "
             "mean_mag=%" PRId64 " median_mag=%" PRId64 " north=%d",
             count, counts[0], counts[1], counts[2], counts[3],
             mean, median, reg_north(registry));
}
