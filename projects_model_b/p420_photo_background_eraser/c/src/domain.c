#include "common.h"

Image *dom_create(const char *id, int width, int height, int bg)
{
    Image *image;
    if (width < 1 || height < 1 || width > MAX_SIDE || height > MAX_SIDE) {
        err_set("OUT_OF_BOUNDS");
        return NULL;
    }
    if ((int64_t)width * height > MAX_AREA || bg < 0 || bg > 0xFFFFFF) {
        err_set("OUT_OF_BOUNDS");
        return NULL;
    }
    image = (Image *)calloc(1, sizeof(Image));
    if (image == NULL) {
        err_set("INTERNAL");
        return NULL;
    }
    strcpy(image->id, id);
    image->width = width;
    image->height = height;
    image->area = width * height;
    image->base_bg = bg;
    image->bg = bg;
    image->mask = (unsigned char *)calloc((size_t)image->area, sizeof(unsigned char));
    if (image->mask == NULL) {
        free(image);
        err_set("INTERNAL");
        return NULL;
    }
    return image;
}

void dom_free(Image *image)
{
    if (image == NULL) {
        return;
    }
    free(image->mask);
    free(image->journal);
    free(image);
}

int dom_erased(const Image *image)
{
    int total = 0;
    for (int index = 0; index < image->area; index++) {
        total += image->mask[index] != 0;
    }
    return total;
}

int dom_coverage(const Image *image)
{
    int64_t erased = (int64_t)dom_erased(image);
    return (int)((erased * 10000) / image->area);
}

const char *dom_state(const Image *image)
{
    int coverage = dom_coverage(image);
    if (coverage == 0) {
        return "untouched";
    }
    if (coverage == 10000) {
        return "ready";
    }
    return "editing";
}

bool dom_valid_rect(const Image *image, int x, int y, int w, int h)
{
    return x >= 0 && y >= 0 && w >= 1 && h >= 1 &&
           x + w <= image->width && y + h <= image->height;
}
