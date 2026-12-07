#include "app.h"

int coverage_bps(int subject, int pixels) {
    if (pixels <= 0) {
        return 0;
    }
    return (subject * 10000) / pixels;
}

int subject_mean(const Image *image) {
    int total = 0;
    int count = 0;
    int limit = image->width * image->height;
    for (int i = 0; i < limit; ++i) {
        if (image->mask[i] == 0) {
            total += image->pixels[i];
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void bbox_text(const Image *image, char *out, size_t cap) {
    Box box = bbox_of(image);
    if (!box.found) {
        snprintf(out, cap, "-");
        return;
    }
    snprintf(out, cap, "%d,%d,%d,%d", box.x1, box.y1, box.x2, box.y2);
}

int cmd_query(Store *store, History *history, char **args, int argc) {
    (void)history;
    if (!need_argc(argc, 1)) {
        return 0;
    }
    if (!need_id(args[0])) {
        return 0;
    }
    Image *image = store_lookup(store, args[0]);
    if (image == NULL) {
        return 0;
    }
    int subj = 0;
    int total = image->width * image->height;
    for (int i = 0; i < total; ++i) {
        if (image->mask[i] == 0) {
            subj += 1;
        }
    }
    int pixels = total;
    int background = pixels - subj;
    int ratio = coverage_bps(subj, pixels);
    int mean = subject_mean(image);
    char box[32];
    bbox_text(image, box, sizeof(box));
    printf("IMG %s %d %d %d %d %d %d %s\n", args[0], image->width, image->height,
           subj, background, ratio, mean, box);
    return 1;
}
