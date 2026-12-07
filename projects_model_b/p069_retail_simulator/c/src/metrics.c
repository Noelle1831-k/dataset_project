#include "common.h"

static int compare_prices(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_kpis(const StoreState *state, Kpis *kpis) {
    memset(kpis, 0, sizeof(*kpis));
    int64_t total_price = 0;
    int64_t total_stock = 0;
    int64_t prices[MAX_PRODUCTS];
    int count = 0;
    for (int index = 0; index < state->count; ++index) {
        const Product *item = &state->products[index];
        total_price += item->price;
        total_stock += item->stock;
        kpis->revenue += item->revenue;
        kpis->margin += item->margin;
        kpis->sold += item->sold;
        prices[count] = item->price;
        count += 1;
    }
    if (count > 0) {
        kpis->avg_price = total_price / count;
        kpis->avg_stock = total_stock / count;
        qsort(prices, (size_t)count, sizeof(int64_t), compare_prices);
        kpis->median_price = prices[(count - 1) / 2];
    }
    if (kpis->revenue > 0) {
        kpis->margin_bps = dom_trunc_div(kpis->margin * 10000, kpis->revenue);
    }
}

void met_print_filter(int matched, Product *const rows[], int count) {
    printf("FILTER matched=%d shown=%d\n", matched, count);
    for (int index = 0; index < count; ++index) {
        const Product *item = rows[index];
        printf("PRODUCT sku=%s price=%" PRId64 " stock=%" PRId64
               " sold=%" PRId64 " margin=%" PRId64 "\n",
               item->sku, item->price, item->stock, item->sold, item->margin);
    }
}

void met_print_report(const Summary *summary, const Kpis *kpis,
                      Product *const top[], int count) {
    printf("REPORT tick=%" PRId64 " products=%" PRId64 " capital=%" PRId64
           " inventory=%" PRId64 " equity=%" PRId64 " revenue=%" PRId64
           " margin=%" PRId64 " sold=%" PRId64 " reputation=%" PRId64
           " history=%" PRId64 "\n",
           summary->tick, summary->products, summary->capital,
           summary->inventory, summary->equity, kpis->revenue, kpis->margin,
           kpis->sold, summary->reputation, summary->history);
    printf("KPI avg_price=%" PRId64 " median_price=%" PRId64
           " avg_stock=%" PRId64 " margin_bps=%" PRId64 "\n",
           kpis->avg_price, kpis->median_price, kpis->avg_stock,
           kpis->margin_bps);
    for (int index = 0; index < count; ++index) {
        const Product *item = top[index];
        printf("TOP rank=%d sku=%s margin=%" PRId64 " revenue=%" PRId64 "\n",
               index + 1, item->sku, item->margin, item->revenue);
    }
}
