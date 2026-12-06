#include "app.h"

int focus_score(const Image *image) {
    int total = 0;
    int width = image->w;
    int height = image->h;
    for (int y = 0; y < height; y += 1) {
        for (int x = 0; x < width; x += 1) {
            int index = y * width + x;
            if (x + 1 < width) {
                total += abs(image->pixels[index] - image->pixels[index + 1]);
            }
            if (y + 1 < height) {
                total += abs(image->pixels[index] - image->pixels[index + width]);
            }
        }
    }
    return total;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->focus != b->focus) {
        return a->focus > b->focus ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

int rank_rows(Store *store, int limit, RankRow *rows) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        Image *image = &store->images[i];
        long long total = 0;
        for (int j = 0; j < image->w * image->h; j += 1) {
            total += image->pixels[j];
        }
        snprintf(rows[count].ident, sizeof(rows[count].ident), "%s", image->ident);
        rows[count].focus = focus_score(image);
        rows[count].total = total;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    if (count > limit) {
        count = limit;
    }
    return count;
}

void command_rank(Store *store, long long limit) {
    if (limit < 1 || limit > 1000) {
        printf("ERR K\n");
        return;
    }
    RankRow rows[MAX_IMAGES];
    int count = rank_rows(store, (int)limit, rows);
    for (int i = 0; i < count; i += 1) {
        printf("RANK %d %s %d %lld\n", i + 1, rows[i].ident, rows[i].focus, rows[i].total);
    }
    printf("END %d\n", count);
}
