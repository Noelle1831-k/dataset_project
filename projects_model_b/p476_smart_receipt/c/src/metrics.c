#include "common.h"

static int compare_amount(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_report(const Registry *registry, FILE *stream) {
    int64_t amounts[MAX_RECEIPTS];
    int64_t category_count[5] = {0, 0, 0, 0, 0};
    int64_t category_total[5] = {0, 0, 0, 0, 0};
    int64_t total = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int count = registry->count;
    int index;

    for (index = 0; index < count; index++) {
        const Receipt *receipt = &registry->items[index];
        int category_index = dom_category_index(receipt->category);
        amounts[index] = receipt->amount;
        total += receipt->amount;
        category_count[category_index]++;
        category_total[category_index] += receipt->amount;
    }
    qsort(amounts, (size_t)count, sizeof(int64_t), compare_amount);
    if (count > 0) {
        mean = total / count;
        if (count % 2 == 1) {
            median = amounts[count / 2];
        } else {
            median = (amounts[count / 2 - 1] + amounts[count / 2]) / 2;
        }
        {
            int rank = (int)((INT64_C(90) * count + 99) / 100);
            int rank_index = rank - 1;
            if (rank_index < 0) rank_index = 0;
            p90 = amounts[rank_index];
        }
    }
    {
        char total_money[32];
        char mean_money[32];
        char median_money[32];
        char p90_money[32];
        dom_money(total, total_money, sizeof(total_money));
        dom_money(mean, mean_money, sizeof(mean_money));
        dom_money(median, median_money, sizeof(median_money));
        dom_money(p90, p90_money, sizeof(p90_money));
        fprintf(stream, "SUMMARY count=%d total=%s mean=%s median=%s p90=%s\n",
                count, total_money, mean_money, median_money, p90_money);
    }
    for (index = 0; index < 5; index++) {
        if (category_count[index] == 0) {
            continue;
        }
        {
            char category_money[32];
            int64_t bps = total == 0 ? 0 : category_total[index] * INT64_C(10000) / total;
            dom_money(category_total[index], category_money, sizeof(category_money));
            fprintf(stream, "CATEGORY %s count=%" PRId64 " total=%s bps=%" PRId64 "\n",
                    CATEGORY_ORDER[index], category_count[index], category_money, bps);
        }
    }
}
