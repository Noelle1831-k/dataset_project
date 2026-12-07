#include "app.h"

static void print_stat(const Image *image) {
    Stats stats;
    stats_compute(image, &stats);
    printf("STAT %s pixels=%lld avgR=%d avgG=%d avgB=%d avgL=%d "
           "medL=%d minL=%d maxL=%d check=%lld\n",
           image->iid, stats.n, stats.avg_r, stats.avg_g, stats.avg_b,
           stats.avg_l, stats.med_l, stats.min_l, stats.max_l, stats.check);
}

static void print_hist(const Image *image) {
    int bins[8];
    histogram_counts(image, bins);
    printf("HIST %s", image->iid);
    for (int index = 0; index < 8; index += 1) {
        printf(" b%d=%d", index, bins[index]);
    }
    printf("\n");
}

static void sort_image_list(Image *list[], int count) {
    for (int index = 1; index < count; index += 1) {
        Image *key = list[index];
        int pos = index;
        while (pos > 0 && strcmp(list[pos - 1]->iid, key->iid) > 0) {
            list[pos] = list[pos - 1];
            pos -= 1;
        }
        list[pos] = key;
    }
}

static void print_list(const Store *store) {
    Image *list[MAX_IMAGES];
    int count = store->count;
    for (int index = 0; index < count; index += 1) {
        list[index] = store->items[index];
    }
    sort_image_list(list, count);
    printf("LIST %d\n", count);
    for (int index = 0; index < count; index += 1) {
        printf("IMG %s %d %d %d\n", list[index]->iid, list[index]->w,
               list[index]->h, list[index]->w * list[index]->h);
    }
}

void query_execute(Store *store, char **tokens, int count) {
    if (count < 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    const char *target = tokens[1];
    if (strcmp(target, "ALL") == 0) {
        if (count == 3 && strcmp(tokens[2], "LIST") == 0) {
            print_list(store);
            return;
        }
        if (count == 5 && strcmp(tokens[2], "TOP") == 0) {
            long long k = 0;
            if (!parse_int(tokens[3], &k)) {
                printf("ERR BAD_ARGS\n");
                return;
            }
            if (!metric_supported(tokens[4])) {
                printf("ERR METRIC\n");
                return;
            }
            if (k < 1 || k > MAX_IMAGES) {
                printf("ERR RANGE\n");
                return;
            }
            top_print(store, (int)k, tokens[4]);
            return;
        }
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!valid_id(target)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (count != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    Image *image = store_get(store, target);
    if (image == NULL) {
        printf("ERR NO_IMAGE\n");
        return;
    }
    if (strcmp(tokens[2], "STAT") == 0) {
        print_stat(image);
        return;
    }
    if (strcmp(tokens[2], "HIST") == 0) {
        print_hist(image);
        return;
    }
    printf("ERR BAD_ARGS\n");
}
