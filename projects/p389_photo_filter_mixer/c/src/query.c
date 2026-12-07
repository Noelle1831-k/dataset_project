#include "app.h"

int total_pixels(Store *st) {
    int total = 0;
    for (int i = 0; i < st->ni; i += 1) {
        total += st->images[i].n;
    }
    return total;
}

void cmd_list(Store *st) {
    printf("LIST images=%d filters=%d pixels=%d\n", st->ni, st->nf, total_pixels(st));
    for (int i = 0; i < st->ni; i += 1) {
        const Image *img = &st->images[i];
        printf("IMG %s %d %d rev=%d hist=%d\n", img->id, img->w, img->h,
               history_revision(img), history_depth(img));
    }
    for (int i = 0; i < st->nf; i += 1) {
        const Filter *filt = &st->filters[i];
        printf("FIL %s %s\n", filt->id, filt->op);
    }
}
