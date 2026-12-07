#include "app.h"

bool history_can_push(const Image *img) {
    return img->hist_len < MAX_HISTORY;
}

bool history_push(Image *img) {
    if (!history_can_push(img)) {
        return false;
    }
    size_t bytes = (size_t)(img->n * 3);
    unsigned char *copy = (unsigned char *)malloc(bytes);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, img->px, bytes);
    img->snaps[img->hist_len] = copy;
    img->hist_len += 1;
    return true;
}

bool history_undo(Image *img) {
    if (img->hist_len <= 0) {
        return false;
    }
    img->hist_len -= 1;
    free(img->px);
    img->px = img->snaps[img->hist_len];
    img->snaps[img->hist_len] = NULL;
    img->rev += 1;
    return true;
}

int history_depth(const Image *img) {
    return img->hist_len;
}

int history_revision(const Image *img) {
    return img->rev;
}
