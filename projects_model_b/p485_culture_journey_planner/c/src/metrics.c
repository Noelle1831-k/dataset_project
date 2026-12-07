#include "common.h"
static void sort_values(int64_t *values, int count)
{
    int i, j;
    for (i = 1; i < count; ++i) {
        int64_t key = values[i];
        j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
}
void met_report(const Registry *registry)
{
    int64_t ratings[MAX_SITES];
    int64_t total = 0;
    int64_t cost = 0;
    int count = registry->count;
    int category_counts[5] = {0, 0, 0, 0, 0};
    int i;
    for (i = 0; i < count; ++i) {
        ratings[i] = registry->items[i].rating;
        total += registry->items[i].rating;
        cost += registry->items[i].cost;
        for (int c = 0; c < dom_category_count; ++c) {
            if (strcmp(registry->items[i].category, dom_categories[c]) == 0) {
                category_counts[c]++;
            }
        }
    }
    sort_values(ratings, count);
    {
        int64_t average = count == 0 ? 0 : total / count;
        int64_t median = count == 0 ? 0 : ratings[(count - 1) / 2];
        int p90_index = count == 0 ? 0 : (9 * count + 9) / 10 - 1;
        int64_t p90 = count == 0 ? 0 : ratings[p90_index];
        printf("REPORT total=%d avg_rating=%" PRId64 " median_rating=%" PRId64
               " p90_rating=%" PRId64 " total_cost=%" PRId64 "\n",
               count, average, median, p90, cost);
    }
    printf("CATEGORIES");
    for (i = 0; i < dom_category_count; ++i) {
        printf(" %s=%d", dom_categories[i], category_counts[i]);
    }
    printf("\n");
}
