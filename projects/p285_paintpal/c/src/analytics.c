#include "app.h"

static int pp_compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static long long pp_median_size(const Item **items, int count) {
    int values[PP_MAX_ITEMS];
    int i = 0;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        values[i] = items[i]->size;
    }
    qsort(values, (size_t)count, sizeof(int), pp_compare_ints);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return ((long long)values[count / 2 - 1] + values[count / 2]) / 2;
}

void pp_stats(const Store *state) {
    const Item *items[PP_MAX_ITEMS];
    const char *blendNames[4] = {"MULTIPLY", "NORMAL", "OVERLAY", "SCREEN"};
    long long layerCount[32];
    long long layerArea[32];
    long long layerWeight[32];
    long long blendCount[4];
    long long blendArea[4];
    long long blendWeight[4];
    long long count = 0;
    long long totalArea = 0;
    long long totalWeight = 0;
    long long opacitySum = 0;
    int layerTotal = 0;
    int blendTotal = 0;
    int bestLayer = -1;
    long long bestCount = 0;
    int total = pp_collect_sorted(state, items, PP_MAX_ITEMS);
    int i = 0;
    int j = 0;
    for (i = 0; i < 32; i += 1) {
        layerCount[i] = 0;
        layerArea[i] = 0;
        layerWeight[i] = 0;
    }
    for (i = 0; i < 4; i += 1) {
        blendCount[i] = 0;
        blendArea[i] = 0;
        blendWeight[i] = 0;
    }
    for (i = 0; i < total; i += 1) {
        const Item *item = items[i];
        long long area = pp_clipped_area(state, item);
        count += 1;
        totalArea += area;
        totalWeight += area * item->opacity;
        opacitySum += item->opacity;
        layerCount[item->layer] += 1;
        layerArea[item->layer] += area;
        layerWeight[item->layer] += area * item->opacity;
        for (j = 0; j < 4; j += 1) {
            if (strcmp(blendNames[j], item->blend) == 0) {
                blendCount[j] += 1;
                blendArea[j] += area;
                blendWeight[j] += area * item->opacity;
                break;
            }
        }
    }
    printf("count %lld\n", count);
    printf("area %lld\n", totalArea);
    printf("weight %lld\n", totalWeight);
    printf("opacity_avg %lld\n", count == 0 ? 0 : opacitySum / count);
    printf("size_median %lld\n", pp_median_size(items, total));
    for (i = 0; i < 32; i += 1) {
        if (layerCount[i] > 0) {
            layerTotal += 1;
            if (layerCount[i] > bestCount) {
                bestLayer = i;
                bestCount = layerCount[i];
            }
        }
    }
    printf("layers %d\n", layerTotal);
    for (i = 0; i < 32; i += 1) {
        if (layerCount[i] > 0) {
            printf("layer %d %lld %lld %lld\n", i, layerCount[i],
                   layerArea[i], layerWeight[i]);
        }
    }
    for (i = 0; i < 4; i += 1) {
        if (blendCount[i] > 0) {
            blendTotal += 1;
        }
    }
    printf("blends %d\n", blendTotal);
    for (i = 0; i < 4; i += 1) {
        if (blendCount[i] > 0) {
            printf("blend %s %lld %lld %lld\n", blendNames[i], blendCount[i],
                   blendArea[i], blendWeight[i]);
        }
    }
    if (bestLayer < 0) {
        printf("top_layer NONE 0\n");
    } else {
        printf("top_layer %d %lld\n", bestLayer, bestCount);
    }
}
