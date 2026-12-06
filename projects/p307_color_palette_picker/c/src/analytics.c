#include "app.h"

int luminance(const Color *color)
{
    return trunc_div(299 * color->r + 587 * color->g + 114 * color->b, 1000);
}

void rgb_to_hsv(const Color *color, int *hue, int *sat, int *val)
{
    int mx = color->r;
    int mn = color->r;
    int h = 0;
    if (color->g > mx) {
        mx = color->g;
    }
    if (color->b > mx) {
        mx = color->b;
    }
    if (color->g < mn) {
        mn = color->g;
    }
    if (color->b < mn) {
        mn = color->b;
    }
    int delta = mx - mn;
    if (delta == 0) {
        h = 0;
    } else if (mx == color->r) {
        h = trunc_div(60 * (color->g - color->b), delta);
    } else if (mx == color->g) {
        h = 120 + trunc_div(60 * (color->b - color->r), delta);
    } else {
        h = 240 + trunc_div(60 * (color->r - color->g), delta);
    }
    while (h < 0) {
        h += 360;
    }
    h = h % 360;
    *hue = h;
    *sat = mx == 0 ? 0 : trunc_div(delta * 100, mx);
    *val = mx;
}

void hsv_to_rgb(int hue, int sat, int val, Color *color)
{
    int h = hue % 360;
    while (h < 0) {
        h += 360;
    }
    if (sat <= 0) {
        color->r = val;
        color->g = val;
        color->b = val;
        return;
    }
    int saturation = sat > 100 ? 100 : sat;
    int mx = val;
    int mn = trunc_div(mx * (100 - saturation), 100);
    int delta = mx - mn;
    int sector = h / 60;
    int frac = h % 60;
    int rise = trunc_div(delta * frac, 60);
    int fall = trunc_div(delta * (60 - frac), 60);
    if (sector == 0) {
        color->r = mx;
        color->g = mn + rise;
        color->b = mn;
        return;
    }
    if (sector == 1) {
        color->r = mn + fall;
        color->g = mx;
        color->b = mn;
        return;
    }
    if (sector == 2) {
        color->r = mn;
        color->g = mx;
        color->b = mn + rise;
        return;
    }
    if (sector == 3) {
        color->r = mn;
        color->g = mn + fall;
        color->b = mx;
        return;
    }
    if (sector == 4) {
        color->r = mn + rise;
        color->g = mn;
        color->b = mx;
        return;
    }
    color->r = mx;
    color->g = mn;
    color->b = mn + fall;
}

void print_harmony(const char *scheme, const Color *base)
{
    Color colors[3];
    char buffer[8];
    int hue = 0;
    int sat = 0;
    int val = 0;
    rgb_to_hsv(base, &hue, &sat, &val);
    if (strcmp(scheme, "comp") == 0) {
        int partner = (hue + 180) % 360;
        int shade = trunc_div(val * 70, 100);
        hsv_to_rgb(hue, sat, val, &colors[0]);
        hsv_to_rgb(partner, sat, val, &colors[1]);
        hsv_to_rgb(partner, sat, shade, &colors[2]);
    } else if (strcmp(scheme, "analog") == 0) {
        hsv_to_rgb(hue - 30, sat, val, &colors[0]);
        hsv_to_rgb(hue, sat, val, &colors[1]);
        hsv_to_rgb(hue + 30, sat, val, &colors[2]);
    } else {
        hsv_to_rgb(hue, sat, val, &colors[0]);
        hsv_to_rgb(hue + 120, sat, val, &colors[1]);
        hsv_to_rgb(hue + 240, sat, val, &colors[2]);
    }
    printf("HARMONY %s 3\n", scheme);
    for (int i = 0; i < 3; i += 1) {
        format_hex(&colors[i], buffer);
        printf("%s\n", buffer);
    }
}

static int int_compare(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_of(int *values, int count)
{
    int mid;
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), int_compare);
    mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return trunc_div(values[mid - 1] + values[mid], 2);
}

void print_stats(const Store *store)
{
    int total_colors = 0;
    int total = 0;
    int colors = 0;
    int *lums = NULL;
    int mean;
    int median;
    for (int i = 0; i < store->count; i += 1) {
        total_colors += store->items[i].color_count;
    }
    if (total_colors > 0) {
        lums = (int *)malloc(sizeof(int) * (size_t)total_colors);
    }
    for (int i = 0; i < store->count; i += 1) {
        const Photo *photo = &store->items[i];
        for (int j = 0; j < photo->color_count; j += 1) {
            int value = luminance(&photo->colors[j]);
            if (lums != NULL) {
                lums[colors] = value;
                colors += 1;
            }
            total += value;
        }
    }
    mean = colors == 0 ? 0 : trunc_div(total, colors);
    median = lums == NULL ? 0 : median_of(lums, colors);
    printf("STATS photos=%d colors=%d palettes=%d mean_lum=%d median_lum=%d\n",
           store->count, colors, store_palette_count(store), mean, median);
    free(lums);
}
