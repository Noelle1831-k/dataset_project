#include "common.h"

static const char *const kFilterOrder[] = {"artistic", "bw", "none", "sepia", "vintage"};

int64_t met_mean_bp(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += values[index];
    }
    return total * 100 / count;
}

static int compare_values(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : (left > right ? 1 : 0);
}

int64_t met_percentile(int64_t *values, int count, int rank) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    int64_t index = (int64_t)(count - 1) * rank / 100;
    return values[(size_t)index];
}

int64_t met_median(int64_t *values, int count) {
    return met_percentile(values, count, 50);
}

const char *met_top_filter(const Registry *registry) {
    if (registry->count == 0) {
        return "none";
    }
    const char *best_name = "none";
    int64_t best_count = -1;
    for (size_t index = 0; index < sizeof(kFilterOrder) / sizeof(kFilterOrder[0]); ++index) {
        int64_t count = reg_count_filter(registry, kFilterOrder[index]);
        if (count > best_count) {
            best_name = kFilterOrder[index];
            best_count = count;
        }
    }
    return best_name;
}

bool met_format_photo(const Photo *photo, char *out, size_t cap) {
    int written = snprintf(out, cap,
                           "PHOTO id=%s filter=%s intensity=%" PRId64 " pixels=%" PRId64
                           " score=%" PRId64 " revisions=%" PRId64,
                           photo->photo_id, photo->filter_name, photo->intensity, photo->pixels,
                           dom_score(photo), photo->revisions);
    return written >= 0 && (size_t)written < cap;
}

bool met_render_report(const Registry *registry, const Journal *journal, char *out, size_t cap) {
    int64_t intensities[MAX_PHOTOS];
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        intensities[count++] = registry->photos[index].intensity;
    }
    int64_t median_value = met_median(intensities, count);
    int64_t p90_value = met_percentile(intensities, count, 90);
    int written = snprintf(out, cap,
                           "REPORT photos=%" PRId64 " edited=%" PRId64 " rollbacks=%" PRId64
                           " mean_intensity_bp=%" PRId64 " median_intensity=%" PRId64
                           " p90_intensity=%" PRId64 " total_pixels=%" PRId64
                           " top_filter=%s history=%" PRId64,
                           reg_size(registry), registry->edits, registry->rollbacks,
                           met_mean_bp(intensities, count), median_value, p90_value,
                           reg_total_pixels(registry), met_top_filter(registry),
                           jrn_total_depth(journal));
    return written >= 0 && (size_t)written < cap;
}
