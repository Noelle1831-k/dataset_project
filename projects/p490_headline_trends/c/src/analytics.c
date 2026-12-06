#include "app.h"

static int compare_score(const void *left, const void *right) {
    long long a = *(const long long *) left;
    long long b = *(const long long *) right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void stats_line(Globals *g, char *out, int out_size) {
    long long total_views = 0;
    long long total_sent = 0;
    int count = g->count;
    if (count <= 0) {
        snprintf(out, (size_t) out_size, "STATS 0 0 0 0 none");
        return;
    }
    long long *scores = (long long *) malloc((size_t) count * sizeof(long long));
    long long *cat_views = (long long *) malloc((size_t) count * sizeof(long long));
    char (*cats)[MAX_CAT] = malloc((size_t) count * sizeof(char[MAX_CAT]));
    if (scores == NULL || cat_views == NULL || cats == NULL) {
        free(scores);
        free(cat_views);
        free(cats);
        snprintf(out, (size_t) out_size, "STATS 0 0 0 0 none");
        return;
    }
    int ncat = 0;
    for (int i = 0; i < count; i += 1) {
        Item *item = &g->items[i];
        total_views += item->views;
        total_sent += item->sentiment;
        scores[i] = score_of(item, g->clock);
        int found = -1;
        for (int j = 0; j < ncat; j += 1) {
            if (strcmp(cats[j], item->category) == 0) {
                found = j;
                break;
            }
        }
        if (found >= 0) {
            cat_views[found] += item->views;
        } else {
            strcpy(cats[ncat], item->category);
            cat_views[ncat] = item->views;
            ncat += 1;
        }
    }
    long long mean_sent = div_trunc(total_sent, (long long) count);
    qsort(scores, (size_t) count, sizeof(long long), compare_score);
    long long median = 0;
    if (count % 2 == 1) {
        median = scores[count / 2];
    } else {
        median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    }
    long long best_views = -1;
    int best = 0;
    for (int j = 0; j < ncat; j += 1) {
        if (cat_views[j] > best_views) {
            best_views = cat_views[j];
            best = j;
        } else if (cat_views[j] == best_views && strcmp(cats[j], cats[best]) < 0) {
            best = j;
        }
    }
    snprintf(out, (size_t) out_size, "STATS %d %lld %lld %lld %s",
             count, total_views, mean_sent, median, cats[best]);
    free(scores);
    free(cat_views);
    free(cats);
}
