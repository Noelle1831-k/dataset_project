#include "common.h"

static int dom_known(const char *value, const char *const choices[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (strcmp(value, choices[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int dom_build(const char *ident, int64_t width, int64_t height,
              const char *fmt, const char *mode, ImageRecord *record) {
    static const char *const formats[] = {"JPEG", "PNG", "GIF"};
    static const char *const modes[] = {"FIT", "CROP", "STRETCH"};
    if (width < 1 || width > 20000 || height < 1 || height > 20000) {
        return 0;
    }
    if (!dom_known(fmt, formats, 3) || !dom_known(mode, modes, 3)) {
        return 0;
    }
    memset(record, 0, sizeof(*record));
    snprintf(record->id, sizeof(record->id), "%s", ident);
    record->width = width;
    record->height = height;
    snprintf(record->fmt, sizeof(record->fmt), "%s", fmt);
    snprintf(record->mode, sizeof(record->mode), "%s", mode);
    return 1;
}

void dom_effective_size(const ImageRecord *record, int64_t *width, int64_t *height) {
    if (record->out_w > 0 && record->out_h > 0) {
        *width = record->out_w;
        *height = record->out_h;
        return;
    }
    *width = record->width;
    *height = record->height;
}

int64_t dom_area(const ImageRecord *record) {
    int64_t width = 0;
    int64_t height = 0;
    dom_effective_size(record, &width, &height);
    return width * height;
}

void dom_resize(const ImageRecord *record, int64_t target_w, int64_t target_h,
                int64_t *out_w, int64_t *out_h) {
    if (strcmp(record->mode, "STRETCH") == 0 || strcmp(record->mode, "CROP") == 0) {
        *out_w = target_w;
        *out_h = target_h;
        return;
    }
    int64_t scale_w = target_w * 10000 / record->width;
    int64_t scale_h = target_h * 10000 / record->height;
    int64_t scale = scale_w < scale_h ? scale_w : scale_h;
    *out_w = record->width * scale / 10000;
    *out_h = record->height * scale / 10000;
    if (*out_w < 1) {
        *out_w = 1;
    }
    if (*out_h < 1) {
        *out_h = 1;
    }
}
