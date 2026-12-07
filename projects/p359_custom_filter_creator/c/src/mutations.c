#include "app.h"

int transform_grid(const int *grid, int width, int height, const Filter *preset,
                   int *out) {
    int count = width * height;
    if (count <= 0) {
        return 0;
    }
    int index = 0;
    for (index = 0; index < count; index += 1) {
        out[index] = clamp_pixel((long long)grid[index] + preset->brightness);
    }
    long long factor = 100 + preset->contrast;
    for (index = 0; index < count; index += 1) {
        long long delta = ((long long)out[index] - 128) * factor;
        out[index] = clamp_pixel(128 + trunc_div(delta, 100));
    }
    long long total = grid_sum(out, count);
    int mean = (int)(total / count);
    long long saturation = preset->saturation;
    for (index = 0; index < count; index += 1) {
        long long delta = ((long long)out[index] - mean) * saturation;
        out[index] = clamp_pixel(mean + trunc_div(delta, 100));
    }
    int radius = preset->blur;
    if (radius <= 0) {
        return 1;
    }
    int *temp = (int *)malloc(sizeof(int) * (size_t)count);
    if (temp == NULL) {
        return 0;
    }
    int y = 0;
    while (y < height) {
        int y0 = y - radius;
        int y1 = y + radius;
        if (y0 < 0) {
            y0 = 0;
        }
        if (y1 > height - 1) {
            y1 = height - 1;
        }
        int x = 0;
        for (x = 0; x < width; x += 1) {
            int x0 = x - radius;
            int x1 = x + radius;
            if (x0 < 0) {
                x0 = 0;
            }
            if (x1 > width - 1) {
                x1 = width - 1;
            }
            long long acc = 0;
            int cnt = 0;
            int yy = y0;
            while (yy <= y1) {
                int base = yy * width;
                int xx = x0;
                while (xx <= x1) {
                    acc += out[base + xx];
                    cnt += 1;
                    xx += 1;
                }
                yy += 1;
            }
            temp[y * width + x] = (int)(acc / cnt);
        }
        y += 1;
    }
    memcpy(out, temp, sizeof(int) * (size_t)count);
    free(temp);
    return 1;
}

void handle_image(State *state, char **tokens, int count, char *out) {
    if (count != 5) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *image_id = tokens[1];
    if (!valid_id(image_id)) {
        sprintf(out, "ERR ARG");
        return;
    }
    long long width = 0;
    long long height = 0;
    long long seed = 0;
    if (!parse_int(tokens[2], &width) || !parse_int(tokens[3], &height) ||
        !parse_int(tokens[4], &seed)) {
        sprintf(out, "ERR ARG");
        return;
    }
    if (!in_range(width, 1, 64) || !in_range(height, 1, 64)) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    if (width * height > MAX_PIXELS) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    if (!in_range(seed, 0, SEED_MAX)) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    if (find_image(state, image_id) != NULL) {
        sprintf(out, "ERR EXISTS");
        return;
    }
    if (state->image_count >= MAX_IMAGES) {
        sprintf(out, "ERR CAPACITY");
        return;
    }
    int *grid = gen_grid((int)width, (int)height, seed);
    if (grid == NULL) {
        sprintf(out, "ERR CAPACITY");
        return;
    }
    add_image(state, image_id, (int)width, (int)height, grid);
    record_image(state, image_id);
    long long checksum = grid_checksum(grid, (int)(width * height));
    sprintf(out, "OK IMAGE %s %d %d %lld", image_id, (int)width, (int)height,
            checksum);
}

void handle_filter(State *state, char **tokens, int count, char *out) {
    if (count != 6) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *filter_id = tokens[1];
    if (!valid_id(filter_id)) {
        sprintf(out, "ERR ARG");
        return;
    }
    long long values[4];
    int slot = 0;
    while (slot < 4) {
        if (!parse_int(tokens[slot + 2], &values[slot])) {
            sprintf(out, "ERR ARG");
            return;
        }
        slot += 1;
    }
    long long brightness = values[0];
    long long contrast = values[1];
    long long saturation = values[2];
    long long blur = values[3];
    if (!in_range(brightness, -100, 100) || !in_range(contrast, -100, 100)) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    if (!in_range(saturation, 0, 200) || !in_range(blur, 0, 5)) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    if (find_filter(state, filter_id) != NULL) {
        sprintf(out, "ERR EXISTS");
        return;
    }
    if (state->filter_count >= MAX_FILTERS) {
        sprintf(out, "ERR CAPACITY");
        return;
    }
    add_filter(state, filter_id, (int)brightness, (int)contrast,
               (int)saturation, (int)blur);
    record_filter(state, filter_id);
    sprintf(out, "OK FILTER %s %lld %lld %lld %lld", filter_id, brightness,
            contrast, saturation, blur);
}

void handle_apply(State *state, char **tokens, int count, char *out) {
    if (count != 3) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *image_id = tokens[1];
    char *filter_id = tokens[2];
    if (!valid_id(image_id) || !valid_id(filter_id)) {
        sprintf(out, "ERR ARG");
        return;
    }
    Image *image = find_image(state, image_id);
    if (image == NULL) {
        sprintf(out, "ERR NOTFOUND");
        return;
    }
    Filter *preset = find_filter(state, filter_id);
    if (preset == NULL) {
        sprintf(out, "ERR NOTFOUND");
        return;
    }
    int count_pixels = image->w * image->h;
    int *next = (int *)malloc(sizeof(int) * (size_t)count_pixels);
    if (next == NULL) {
        sprintf(out, "ERR CAPACITY");
        return;
    }
    if (!transform_grid(image->grid, image->w, image->h, preset, next)) {
        free(next);
        sprintf(out, "ERR CAPACITY");
        return;
    }
    int *old_grid = image->grid;
    image->grid = next;
    record_apply(state, image_id, old_grid, count_pixels);
    state->applies += 1;
    Metrics metrics = grid_metrics(next, count_pixels);
    sprintf(out, "OK APPLY %s %s %lld %d %d %d", image_id, filter_id,
            metrics.checksum, metrics.mean, metrics.min_value, metrics.max_value);
}
