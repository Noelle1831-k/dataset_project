#include "common.h"

static int met_compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_summary_line(const Registry *registry, char *out, size_t cap) {
    Photo photos[MAX_PHOTOS];
    int count = reg_all(registry, photos, MAX_PHOTOS);
    int64_t scores[MAX_PHOTOS];
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        scores[index] = photos[index].score;
        total += photos[index].score;
    }
    qsort(scores, (size_t)count, sizeof(int64_t), met_compare_scores);
    int64_t mean = count > 0 ? total / count : 0;
    int64_t median = 0;
    if (count > 0) {
        int middle = count / 2;
        median = count % 2 == 1 ? scores[middle]
                                : (scores[middle - 1] + scores[middle]) / 2;
    }
    int64_t lowest = count > 0 ? scores[0] : 0;
    int64_t highest = count > 0 ? scores[count - 1] : 0;
    StyleCounts styles = reg_style_counts(registry);
    snprintf(out, cap,
             "OK SUMMARY count=%d mean_score=%" PRId64 " median_score=%" PRId64
             " min_score=%" PRId64 " max_score=%" PRId64
             " color=%" PRId64 " blur=%" PRId64 " gradient=%" PRId64,
             count, mean, median, lowest, highest, styles.color, styles.blur,
             styles.gradient);
}

void met_report_line(const Photo *photo, char *out, size_t cap) {
    int64_t coverage = dom_coverage_bp(photo->mask_px, dom_total_px(photo));
    snprintf(out, cap,
             "OK REPORT id=%s width=%" PRId64 " height=%" PRId64
             " subject_px=%" PRId64 " mask_px=%" PRId64
             " score=%" PRId64 " coverage_bp=%" PRId64
             " bg_style=%s radius=%" PRId64 " tolerance=%" PRId64
             " state=%s versions=%" PRId64,
             photo->photo_id, photo->width, photo->height, photo->subject_px,
             photo->mask_px, photo->score, coverage, photo->bg_style,
             photo->radius, photo->tolerance, photo->state, photo->version);
}
