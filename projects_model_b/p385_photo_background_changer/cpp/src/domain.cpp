#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 dom_bounded(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 dom_total_px(const Photo &photo) {
    return photo.width * photo.height;
}

i64 dom_coverage_bp(i64 pixels, i64 total_px) {
    if (total_px <= 0) {
        return 0;
    }
    return pixels * 10000 / total_px;
}

Photo dom_make_photo(const string &photo_id, i64 width, i64 height,
                     i64 subject_px, const string &bg_style) {
    Photo photo;
    photo.photo_id = photo_id;
    photo.width = width;
    photo.height = height;
    photo.subject_px = subject_px;
    photo.bg_style = bg_style;
    photo.state = "ready";
    photo.mask_px = subject_px;
    photo.radius = 0;
    photo.tolerance = 0;
    photo.version = 1;
    const i64 total = width * height;
    const i64 initial = 6000 + dom_coverage_bp(subject_px, total) / 4;
    photo.score = dom_bounded(initial, 0, 10000);
    return photo;
}

i64 dom_score_for_mask(i64 mask_px, i64 subject_px) {
    const i64 gap = mask_px >= subject_px ? mask_px - subject_px
                                         : subject_px - mask_px;
    const i64 denominator = subject_px > 0 ? subject_px : 1;
    return dom_bounded(10000 - gap * 10000 / denominator, 0, 10000);
}

i64 dom_score_after_refine(i64 score, i64 radius, i64 tolerance) {
    const i64 quality = dom_bounded(
        5000 + tolerance * 40 + (20 - radius) * 100, 0, 10000);
    return dom_bounded((score * 2 + quality) / 3, 0, 10000);
}

}  // namespace engine
