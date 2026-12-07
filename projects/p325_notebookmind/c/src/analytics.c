#include "app.h"

static int compare_weights(const void *left, const void *right) {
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

Stats page_statistics(Store *store, int page) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    Idea ideas[IDEA_CAP];
    int count = ideas_on_page(store, page, ideas, IDEA_CAP);
    stats.count = count;
    if (count == 0) {
        return stats;
    }
    int weights[IDEA_CAP];
    char colors[IDEA_CAP][32];
    int color_count = 0;
    for (int i = 0; i < count; i += 1) {
        stats.sum += ideas[i].weight;
        weights[i] = ideas[i].weight;
        int seen = 0;
        for (int c = 0; c < color_count; c += 1) {
            if (strcmp(colors[c], ideas[i].color) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            strncpy(colors[color_count], ideas[i].color, 31);
            colors[color_count][31] = '\0';
            color_count += 1;
        }
        if (strcmp(ideas[i].kind, "idea") == 0) {
            stats.idea += 1;
        } else if (strcmp(ideas[i].kind, "map") == 0) {
            stats.map += 1;
        } else if (strcmp(ideas[i].kind, "flow") == 0) {
            stats.flow += 1;
        } else {
            stats.diagram += 1;
        }
    }
    qsort(weights, (size_t)count, sizeof(int), compare_weights);
    stats.avg = stats.sum / count;
    if (count % 2 == 1) {
        stats.median = weights[count / 2];
    } else {
        stats.median = weights[count / 2 - 1];
    }
    stats.min = weights[0];
    stats.max = weights[count - 1];
    stats.colors = color_count;
    return stats;
}

void print_stats(Store *store, int page) {
    Stats stats = page_statistics(store, page);
    printf("STATS %d %d %d %d %d %d %d %d %d %d %d\n",
           stats.count, stats.sum, stats.avg, stats.median, stats.min,
           stats.max, stats.colors, stats.idea, stats.map, stats.flow,
           stats.diagram);
}
