#include "common.h"

int64_t frame_border(Frame frame) {
    switch (frame) {
    case FR_OAK: return 8;
    case FR_GOLD: return 12;
    case FR_FILM: return 16;
    case FR_LINEN: return 20;
    default: return 0;
    }
}

Dims dom_dims(const Photo *photo) {
    int64_t width = (photo->native_w * photo->scale_bp + 9999) / 10000;
    int64_t height = (photo->native_h * photo->scale_bp + 9999) / 10000;
    int64_t border = frame_border(photo->frame);
    width += 2 * border;
    height += 2 * border;
    if (photo->rotation == 90 || photo->rotation == 270) {
        int64_t swap = width;
        width = height;
        height = swap;
    }
    Dims dims = {width, height, width * height};
    return dims;
}

int64_t dom_visible_area(const Photo *photo) {
    if (!photo->placed) return 0;
    Dims dims = dom_dims(photo);
    int64_t left = photo->x > 0 ? photo->x : 0;
    int64_t top = photo->y > 0 ? photo->y : 0;
    int64_t right = photo->x + dims.width;
    int64_t bottom = photo->y + dims.height;
    if (right > CANVAS) right = CANVAS;
    if (bottom > CANVAS) bottom = CANVAS;
    if (right <= left || bottom <= top) return 0;
    return (right - left) * (bottom - top);
}
