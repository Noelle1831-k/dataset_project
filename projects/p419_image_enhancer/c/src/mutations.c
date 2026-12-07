#include "app.h"

static void failure(const char *code) {
    printf("ERR %s\n", code);
}

static void create_image(Store *store, History *history, char **tokens, int count) {
    if (count != 7) {
        failure("BAD_ARGS");
        return;
    }
    const char *iid = tokens[1];
    if (!valid_id(iid)) {
        failure("BAD_ID");
        return;
    }
    long long nums[5];
    if (!parse_args(tokens, count, 2, 5, nums)) {
        failure("BAD_ARGS");
        return;
    }
    long long w = nums[0], h = nums[1], r = nums[2], g = nums[3], b = nums[4];
    if (w < 1 || w > MAX_DIM || h < 1 || h > MAX_DIM) {
        failure("RANGE");
        return;
    }
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        failure("RANGE");
        return;
    }
    if (store_has(store, iid)) {
        failure("DUP_ID");
        return;
    }
    if (store_count(store) >= MAX_IMAGES) {
        failure("CAPACITY");
        return;
    }
    Image *image = image_new(iid, (int)w, (int)h, (int)r, (int)g, (int)b);
    if (image == NULL) {
        failure("MEMORY");
        return;
    }
    history_record(history, iid, NULL);
    if (!store_add(store, image)) {
        image_free(image);
        failure("CAPACITY");
        return;
    }
    printf("OK CREATE %s %lld %lld\n", iid, w, h);
}

static void set_pixel(Store *store, History *history, char **tokens, int count) {
    if (count != 7) {
        failure("BAD_ARGS");
        return;
    }
    const char *iid = tokens[1];
    if (!valid_id(iid)) {
        failure("BAD_ID");
        return;
    }
    long long nums[5];
    if (!parse_args(tokens, count, 2, 5, nums)) {
        failure("BAD_ARGS");
        return;
    }
    Image *image = store_get(store, iid);
    if (image == NULL) {
        failure("NO_IMAGE");
        return;
    }
    long long x = nums[0], y = nums[1], r = nums[2], g = nums[3], b = nums[4];
    if (x < 0 || x >= image->w || y < 0 || y >= image->h) {
        failure("RANGE");
        return;
    }
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        failure("RANGE");
        return;
    }
    history_record(history, iid, image);
    image_put(image, (int)x, (int)y, (int)r, (int)g, (int)b);
    printf("OK SET %s %lld %lld\n", iid, x, y);
}

static void adjust_image(Store *store, History *history, char **tokens, int count) {
    if (count != 5) {
        failure("BAD_ARGS");
        return;
    }
    const char *iid = tokens[1];
    if (!valid_id(iid)) {
        failure("BAD_ID");
        return;
    }
    long long nums[3];
    if (!parse_args(tokens, count, 2, 3, nums)) {
        failure("BAD_ARGS");
        return;
    }
    Image *image = store_get(store, iid);
    if (image == NULL) {
        failure("NO_IMAGE");
        return;
    }
    long long bright = nums[0], contrast = nums[1], saturation = nums[2];
    if (bright < -255 || bright > 255 || contrast < 0 || contrast > 20000 ||
        saturation < 0 || saturation > 20000) {
        failure("RANGE");
        return;
    }
    history_record(history, iid, image);
    for (int pos = 0; pos < image->w * image->h * 3; pos += 3) {
        int r = clamp_ll(128 + div_trunc((image->pix[pos] - 128) * contrast, 10000) + bright);
        int g = clamp_ll(128 + div_trunc((image->pix[pos + 1] - 128) * contrast, 10000) + bright);
        int b = clamp_ll(128 + div_trunc((image->pix[pos + 2] - 128) * contrast, 10000) + bright);
        int gray = luma(r, g, b);
        r = clamp_ll(gray + div_trunc((r - gray) * saturation, 10000));
        g = clamp_ll(gray + div_trunc((g - gray) * saturation, 10000));
        b = clamp_ll(gray + div_trunc((b - gray) * saturation, 10000));
        image->pix[pos] = r;
        image->pix[pos + 1] = g;
        image->pix[pos + 2] = b;
    }
    printf("OK ADJUST %s %d %d\n", iid, image->w, image->h);
}

static void apply_filter(Store *store, History *history, char **tokens, int count) {
    if (count < 3) {
        failure("BAD_ARGS");
        return;
    }
    const char *iid = tokens[1];
    if (!valid_id(iid)) {
        failure("BAD_ID");
        return;
    }
    Image *image = store_get(store, iid);
    if (image == NULL) {
        failure("NO_IMAGE");
        return;
    }
    const char *name = tokens[2];
    if (strcmp(name, "invert") != 0 && strcmp(name, "gray") != 0 &&
        strcmp(name, "sepia") != 0 && strcmp(name, "threshold") != 0) {
        failure("FILTER");
        return;
    }
    long long arg = 0;
    if (strcmp(name, "threshold") == 0) {
        if (count != 4) {
            failure("BAD_ARGS");
            return;
        }
        if (!parse_int(tokens[3], &arg)) {
            failure("BAD_ARGS");
            return;
        }
        if (arg < 0 || arg > 255) {
            failure("RANGE");
            return;
        }
    } else if (count != 3) {
        failure("BAD_ARGS");
        return;
    }
    history_record(history, iid, image);
    for (int pos = 0; pos < image->w * image->h * 3; pos += 3) {
        int r = image->pix[pos];
        int g = image->pix[pos + 1];
        int b = image->pix[pos + 2];
        if (strcmp(name, "invert") == 0) {
            image->pix[pos] = 255 - r;
            image->pix[pos + 1] = 255 - g;
            image->pix[pos + 2] = 255 - b;
        } else if (strcmp(name, "gray") == 0) {
            int value = luma(r, g, b);
            image->pix[pos] = value;
            image->pix[pos + 1] = value;
            image->pix[pos + 2] = value;
        } else if (strcmp(name, "sepia") == 0) {
            image->pix[pos] = clamp_ll(div_trunc(r * 3930 + g * 7690 + b * 1680, 10000));
            image->pix[pos + 1] = clamp_ll(div_trunc(r * 3490 + g * 6860 + b * 1680, 10000));
            image->pix[pos + 2] = clamp_ll(div_trunc(r * 2720 + g * 5340 + b * 1310, 10000));
        } else {
            int value = luma(r, g, b) >= arg ? 255 : 0;
            image->pix[pos] = value;
            image->pix[pos + 1] = value;
            image->pix[pos + 2] = value;
        }
    }
    printf("OK FILTER %s %s\n", iid, name);
}

static void crop_image(Store *store, History *history, char **tokens, int count) {
    if (count != 7) {
        failure("BAD_ARGS");
        return;
    }
    long long nums[4];
    if (!parse_args(tokens, count, 3, 4, nums)) {
        failure("BAD_ARGS");
        return;
    }
    Image *image = store_get(store, tokens[1]);
    if (image == NULL) {
        failure("NO_IMAGE");
        return;
    }
    long long x = nums[0], y = nums[1], w = nums[2], h = nums[3];
    if (x < 0 || y < 0 || w < 1 || h < 1 || x + w > image->w || y + h > image->h) {
        failure("RANGE");
        return;
    }
    Image *cropped = image_new(image->iid, (int)w, (int)h, 0, 0, 0);
    if (cropped == NULL) {
        failure("MEMORY");
        return;
    }
    for (long long yy = y; yy < y + h; yy += 1) {
        for (long long xx = x; xx < x + w; xx += 1) {
            int r, g, b;
            image_pixel(image, (int)xx, (int)yy, &r, &g, &b);
            image_put(cropped, (int)(xx - x), (int)(yy - y), r, g, b);
        }
    }
    history_record(history, image->iid, image);
    store_replace(store, image, cropped);
    printf("OK CROP %s %lld %lld\n", cropped->iid, w, h);
}

static void resize_image(Store *store, History *history, char **tokens, int count) {
    if (count != 5) {
        failure("BAD_ARGS");
        return;
    }
    long long nums[2];
    if (!parse_args(tokens, count, 3, 2, nums)) {
        failure("BAD_ARGS");
        return;
    }
    Image *image = store_get(store, tokens[1]);
    if (image == NULL) {
        failure("NO_IMAGE");
        return;
    }
    long long nw = nums[0], nh = nums[1];
    if (nw < 1 || nw > MAX_DIM || nh < 1 || nh > MAX_DIM) {
        failure("RANGE");
        return;
    }
    Image *resized = image_new(image->iid, (int)nw, (int)nh, 0, 0, 0);
    if (resized == NULL) {
        failure("MEMORY");
        return;
    }
    for (long long yy = 0; yy < nh; yy += 1) {
        int sy = (int)((yy * image->h) / nh);
        for (long long xx = 0; xx < nw; xx += 1) {
            int sx = (int)((xx * image->w) / nw);
            int r, g, b;
            image_pixel(image, sx, sy, &r, &g, &b);
            image_put(resized, (int)xx, (int)yy, r, g, b);
        }
    }
    history_record(history, image->iid, image);
    store_replace(store, image, resized);
    printf("OK RESIZE %s %lld %lld\n", resized->iid, nw, nh);
}

static void transform_image(Store *store, History *history, char **tokens, int count) {
    if (count < 3) {
        failure("BAD_ARGS");
        return;
    }
    const char *iid = tokens[1];
    if (!valid_id(iid)) {
        failure("BAD_ID");
        return;
    }
    const char *mode = tokens[2];
    if (strcmp(mode, "CROP") == 0) {
        crop_image(store, history, tokens, count);
        return;
    }
    if (strcmp(mode, "RESIZE") == 0) {
        resize_image(store, history, tokens, count);
        return;
    }
    if (strcmp(mode, "DELETE") == 0) {
        if (count != 3) {
            failure("BAD_ARGS");
            return;
        }
        Image *image = store_get(store, iid);
        if (image == NULL) {
            failure("NO_IMAGE");
            return;
        }
        history_record(history, iid, image);
        store_remove(store, iid);
        printf("OK DELETE %s\n", iid);
        return;
    }
    failure("BAD_ARGS");
}

void mutate_execute(Store *store, History *history, char **tokens, int count) {
    const char *command = tokens[0];
    if (strcmp(command, "CREATE") == 0) {
        create_image(store, history, tokens, count);
    } else if (strcmp(command, "SET") == 0) {
        set_pixel(store, history, tokens, count);
    } else if (strcmp(command, "ADJUST") == 0) {
        adjust_image(store, history, tokens, count);
    } else if (strcmp(command, "FILTER") == 0) {
        apply_filter(store, history, tokens, count);
    } else if (strcmp(command, "TRANSFORM") == 0) {
        transform_image(store, history, tokens, count);
    } else {
        failure("UNKNOWN_CMD");
    }
}
