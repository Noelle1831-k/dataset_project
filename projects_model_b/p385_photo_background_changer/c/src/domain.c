#include "common.h"

const char * const BG_STYLES[3] = {"color", "blur", "gradient"};
const char * const STATES[2] = {"ready", "edited"};

int64_t dom_bounded(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int64_t dom_total_px(const Photo *photo) {
    return photo->width * photo->height;
}

int64_t dom_coverage_bp(int64_t pixels, int64_t total_px) {
    if (total_px <= 0) {
        return 0;
    }
    return pixels * 10000 / total_px;
}

void dom_make_photo(Photo *photo, const char *photo_id, int64_t width,
                    int64_t height, int64_t subject_px, const char *bg_style) {
    memset(photo, 0, sizeof(*photo));
    snprintf(photo->photo_id, sizeof(photo->photo_id), "%s", photo_id);
    photo->width = width;
    photo->height = height;
    photo->subject_px = subject_px;
    snprintf(photo->bg_style, sizeof(photo->bg_style), "%s", bg_style);
    snprintf(photo->state, sizeof(photo->state), "%s", "ready");
    photo->mask_px = subject_px;
    photo->version = 1;
    int64_t initial = 6000 + dom_coverage_bp(subject_px, width * height) / 4;
    photo->score = dom_bounded(initial, 0, 10000);
}

int64_t dom_score_for_mask(int64_t mask_px, int64_t subject_px) {
    int64_t gap = mask_px >= subject_px ? mask_px - subject_px
                                       : subject_px - mask_px;
    int64_t denominator = subject_px > 0 ? subject_px : 1;
    return dom_bounded(10000 - gap * 10000 / denominator, 0, 10000);
}

int64_t dom_score_after_refine(int64_t score, int64_t radius,
                               int64_t tolerance) {
    int64_t quality = dom_bounded(
        5000 + tolerance * 40 + (20 - radius) * 100, 0, 10000);
    return dom_bounded((score * 2 + quality) / 3, 0, 10000);
}
