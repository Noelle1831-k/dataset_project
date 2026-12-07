/* Domain entities, mode constants and raster validation. */

#include "common.h"

bool dom_valid_dim(int64_t value)
{
    return value >= 1 && value <= MAX_DIM;
}

bool dom_valid_color(int64_t value)
{
    return value >= 0 && value <= 255;
}

void dom_upper_copy(const char *text, char *out, size_t cap)
{
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (text[i] != '\0' && i + 1 < cap) {
        out[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
    out[i] = '\0';
}

bool dom_mode_of(const char *text, char mode[8])
{
    char upper[16];
    dom_upper_copy(text, upper, sizeof(upper));
    if (strcmp(upper, "CUTOUT") == 0 || strcmp(upper, "REFINE") == 0 ||
        strcmp(upper, "REPLACE") == 0) {
        strcpy(mode, upper);
        return true;
    }
    return false;
}

Photo *dom_photo_create(const char *id, int w, int h, int64_t bg)
{
    size_t pixels = (size_t)w * (size_t)h;
    Photo *photo = (Photo *)calloc(1, sizeof(Photo));
    if (photo == NULL) {
        return NULL;
    }
    strncpy(photo->id, id, ID_MAX);
    photo->id[ID_MAX] = '\0';
    photo->w = w;
    photo->h = h;
    photo->colors = (int64_t *)malloc(pixels * sizeof(int64_t));
    photo->masks = (int *)calloc(pixels, sizeof(int));
    if (photo->colors == NULL || photo->masks == NULL) {
        free(photo->colors);
        free(photo->masks);
        free(photo);
        return NULL;
    }
    for (size_t i = 0; i < pixels; ++i) {
        photo->colors[i] = bg;
    }
    jrn_init(&photo->history);
    return photo;
}

void dom_photo_free(Photo *photo)
{
    if (photo == NULL) {
        return;
    }
    jrn_free(&photo->history);
    free(photo->colors);
    free(photo->masks);
    free(photo);
}

int dom_index(const Photo *photo, int x, int y)
{
    return y * photo->w + x;
}

bool dom_inside(const Photo *photo, int x, int y)
{
    return x >= 0 && x < photo->w && y >= 0 && y < photo->h;
}

bool dom_check_invariants(const Photo *photo)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    for (size_t i = 0; i < pixels; ++i) {
        if (photo->masks[i] != 0 && photo->masks[i] != 1) {
            return false;
        }
    }
    return true;
}
