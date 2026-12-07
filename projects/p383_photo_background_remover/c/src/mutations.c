#include "app.h"

int cmd_def(Store *store, History *history, char **args, int argc) {
    if (!need_argc(argc, 4)) {
        return 0;
    }
    if (!need_id(args[0])) {
        return 0;
    }
    long long width;
    long long height;
    long long seed;
    if (!parse_int(args[1], &width) || !parse_int(args[2], &height) || !parse_int(args[3], &seed)) {
        return 0;
    }
    if (!in_range(width, 1, MAX_DIM) || !in_range(height, 1, MAX_DIM)) {
        return 0;
    }
    if (!in_range(seed, 0, 1000)) {
        return 0;
    }
    if (store_find(store, args[0]) >= 0) {
        return fail("EXISTS", args[0]);
    }
    if (store_count(store) >= MAX_IMAGES) {
        return fail("RANGE", "");
    }
    if (!history_push_absent(history, "DEF", args[0])) {
        return 0;
    }
    Image *image = store_create(store, args[0], (int)width, (int)height, (int)seed);
    if (image == NULL) {
        return 0;
    }
    printf("OK DEF %s %d %d\n", image->image_id, image->width, image->height);
    return 1;
}

int cmd_bg(Store *store, History *history, char **args, int argc) {
    if (!need_argc(argc, 2)) {
        return 0;
    }
    if (!need_id(args[0])) {
        return 0;
    }
    long long tolerance;
    if (!parse_int(args[1], &tolerance)) {
        return 0;
    }
    if (!in_range(tolerance, 0, 255)) {
        return 0;
    }
    Image *image = store_lookup(store, args[0]);
    if (image == NULL) {
        return 0;
    }
    if (!history_push_snapshot(history, "BG", args[0], image)) {
        return 0;
    }
    int tone = corners_tone(image);
    image->bg_tone = tone;
    int bgcount = 0;
    int total = image->width * image->height;
    for (int i = 0; i < total; ++i) {
        int diff = image->pixels[i] - tone;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff <= (int)tolerance) {
            image->mask[i] = 1;
            bgcount += 1;
        } else {
            image->mask[i] = 0;
        }
    }
    printf("OK BG %s %d %d\n", args[0], tone, bgcount);
    return 1;
}

int cmd_select(Store *store, History *history, char **args, int argc) {
    if (!need_argc(argc, 5)) {
        return 0;
    }
    if (!need_id(args[0])) {
        return 0;
    }
    long long x1;
    long long y1;
    long long x2;
    long long y2;
    if (!parse_int(args[1], &x1) || !parse_int(args[2], &y1)) {
        return 0;
    }
    if (!parse_int(args[3], &x2) || !parse_int(args[4], &y2)) {
        return 0;
    }
    if (x1 > x2 || y1 > y2) {
        return fail("RANGE", "");
    }
    Image *image = store_lookup(store, args[0]);
    if (image == NULL) {
        return 0;
    }
    if (x1 >= image->width || y1 >= image->height || x2 < 0 || y2 < 0) {
        return fail("RANGE", "");
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 >= image->width) {
        x2 = image->width - 1;
    }
    if (y2 >= image->height) {
        y2 = image->height - 1;
    }
    if (!history_push_snapshot(history, "SELECT", args[0], image)) {
        return 0;
    }
    for (int y = (int)y1; y <= (int)y2; ++y) {
        for (int x = (int)x1; x <= (int)x2; ++x) {
            image->mask[y * image->width + x] = 0;
        }
    }
    int subj = 0;
    int total = image->width * image->height;
    for (int i = 0; i < total; ++i) {
        if (image->mask[i] == 0) {
            subj += 1;
        }
    }
    printf("OK SELECT %s %d %d %d %d %d\n", args[0], (int)x1, (int)y1, (int)x2, (int)y2, subj);
    return 1;
}

int cmd_replace(Store *store, History *history, char **args, int argc) {
    if (!need_argc(argc, 2)) {
        return 0;
    }
    if (!need_id(args[0])) {
        return 0;
    }
    long long color;
    if (!parse_int(args[1], &color)) {
        return 0;
    }
    if (!in_range(color, -1, 255)) {
        return 0;
    }
    Image *image = store_lookup(store, args[0]);
    if (image == NULL) {
        return 0;
    }
    if (!history_push_snapshot(history, "REPLACE", args[0], image)) {
        return 0;
    }
    image->replace_color = (int)color;
    printf("OK REPLACE %s %d\n", args[0], (int)color);
    return 1;
}

int cmd_crop(Store *store, History *history, char **args, int argc) {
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
    Box box = bbox_of(image);
    if (!box.found) {
        fail("EMPTY", args[0]);
        return 0;
    }
    int new_w = box.x2 - box.x1 + 1;
    int new_h = box.y2 - box.y1 + 1;
    if (!history_push_snapshot(history, "CROP", args[0], image)) {
        return 0;
    }
    int pixels[MAX_PIXELS];
    int mask[MAX_PIXELS];
    int at = 0;
    for (int y = box.y1; y <= box.y2; ++y) {
        for (int x = box.x1; x <= box.x2; ++x) {
            int old = y * image->width + x;
            pixels[at] = image->pixels[old];
            mask[at] = image->mask[old];
            at += 1;
        }
    }
    image->width = new_w;
    image->height = new_h;
    for (int i = 0; i < at; ++i) {
        image->pixels[i] = pixels[i];
        image->mask[i] = mask[i];
    }
    printf("OK CROP %s %d %d %d %d %d %d\n", args[0], box.x1, box.y1, box.x2, box.y2, new_w, new_h);
    return 1;
}
