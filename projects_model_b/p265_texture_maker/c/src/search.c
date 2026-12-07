#include "common.h"

bool srch_parse_metric(const char *text, char out[10]) {
    snprintf(out, 10, "%s", text);
    for (int i = 0; out[i] != '\0'; i++) out[i] = (char)tolower((unsigned char)out[i]);
    return strcmp(out, "mean") == 0 || strcmp(out, "max") == 0 || strcmp(out, "edge") == 0
        || strcmp(out, "area") == 0 || strcmp(out, "checksum") == 0;
}

void srch_histogram(const Texture *texture, int bands[4]) {
    memset(bands, 0, 4 * sizeof(int));
    for (int i = 0; i < texture->width * texture->height; i++) {
        int band = texture->grid[i] / 64;
        if (band < 0) band = 0;
        if (band > 3) band = 3;
        bands[band]++;
    }
}

int64_t srch_metric(const Texture *texture, const char *metric) {
    int64_t total = 0;
    int maximum = 0;
    for (int i = 0; i < texture->width * texture->height; i++) {
        total += texture->grid[i];
        if (texture->grid[i] > maximum) maximum = texture->grid[i];
    }
    if (strcmp(metric, "mean") == 0) return total * 100 / (texture->width * texture->height);
    if (strcmp(metric, "max") == 0) return maximum;
    if (strcmp(metric, "edge") == 0) return dom_edge_error(texture);
    if (strcmp(metric, "area") == 0) return (int64_t)texture->width * texture->height;
    return dom_checksum(texture);
}

static int srch_compare(const void *left, const void *right) {
    const LeaderRow *a = (const LeaderRow *)left;
    const LeaderRow *b = (const LeaderRow *)right;
    if (a->value != b->value) return a->value > b->value ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

int srch_leaderboard(Registry *registry, const char *metric, int limit, LeaderRow *rows, int capacity) {
    Texture *textures[MAX_TEXTURES];
    int count = reg_all(registry, textures, MAX_TEXTURES);
    int used = 0;
    for (int i = 0; i < count && used < capacity; i++) {
        rows[used].value = srch_metric(textures[i], metric);
        strcpy(rows[used].ident, textures[i]->ident);
        used++;
    }
    qsort(rows, (size_t)used, sizeof(LeaderRow), srch_compare);
    return used < limit ? used : limit;
}
