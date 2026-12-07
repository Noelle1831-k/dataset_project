#include "common.h"

void met_compute_report(const StoreState *state, Report *report) {
    memset(report, 0, sizeof(*report));
    report->day = state->day;
    report->cash = state->cash;
    report->stock = reg_total_stock(state);
    report->revenue = state->revenue;
    report->profit = state->revenue - state->expense;
    report->sold = state->units_sold;
    if (state->revenue > 0) {
        report->margin = dom_trunc_div(report->profit * 10000, state->revenue);
    }
    snprintf(report->top, sizeof(report->top), "-");
    int64_t prices[MAX_PRODUCTS];
    int count = 0;
    int index = 0;
    while (index < state->product_count) {
        int64_t price = state->products[index].price;
        int spot = count;
        while (spot > 0 && prices[spot - 1] > price) {
            prices[spot] = prices[spot - 1];
            spot -= 1;
        }
        prices[spot] = price;
        count += 1;
        index += 1;
    }
    if (count > 0) {
        int middle = count / 2;
        report->median = count % 2 == 1 ? prices[middle] : (prices[middle - 1] + prices[middle]) / 2;
    }
    int64_t best_units = 0;
    index = 0;
    while (index < state->sold_count) {
        const SoldEntry *entry = &state->sold[index];
        if (entry->units > best_units || (entry->units == best_units && entry->units > 0 && strcmp(entry->sku, report->top) < 0)) {
            snprintf(report->top, sizeof(report->top), "%s", entry->sku);
            best_units = entry->units;
        }
        index += 1;
    }
}

void met_render_report(const StoreState *state, char *out) {
    Report report;
    met_compute_report(state, &report);
    snprintf(out, MAX_LINE, "REPORT day=%" PRId64 " cash=%" PRId64 " stock=%" PRId64 " revenue=%" PRId64 " profit=%" PRId64 " margin_bps=%" PRId64 " sold=%" PRId64 " median_price=%" PRId64 " top_sku=%s",
             report.day, report.cash, report.stock, report.revenue, report.profit,
             report.margin, report.sold, report.median, report.top);
}

void met_render_filter(const SearchRow *rows, int shown, int64_t count, char lines[][MAX_LINE], int *line_count) {
    *line_count = 1;
    snprintf(lines[0], MAX_LINE, "FILTER count=%" PRId64, count);
    int index = 0;
    while (index < shown) {
        snprintf(lines[*line_count], MAX_LINE, "ITEM sku=%s price=%" PRId64 " stock=%" PRId64 " sold=%" PRId64,
                 rows[index].sku, rows[index].price, rows[index].stock, rows[index].sold);
        *line_count += 1;
        index += 1;
    }
}
