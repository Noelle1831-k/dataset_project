#include "common.h"

void out_reset(Output *output) {
    output->count = 0;
}

void out_add(Output *output, const char *format, ...) {
    va_list arguments;
    if (output->count >= ME_OUT_LINES) {
        return;
    }
    va_start(arguments, format);
    vsnprintf(output->lines[output->count], ME_OUT_LEN, format, arguments);
    va_end(arguments);
    output->count += 1;
}

void out_error(Output *output, const char *code) {
    out_add(output, "ERR %s", code);
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t median_value(int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int64_t percentile_90(int64_t *values, int count) {
    int index;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    index = (int)((90LL * count + 99) / 100) - 1;
    if (index < 0) {
        index = 0;
    }
    return values[index];
}

void met_report(Repository *repository, const Line *line, Output *output) {
    Summary summary;
    int64_t totals[ME_MAX_MENUS];
    int64_t etas[ME_MAX_MENUS];
    int confirmed = 0;
    int index;
    if (lex_schema(line, NULL, 0, NULL, 0) != ST_OK) {
        out_error(output, "ARG");
        return;
    }
    memset(&summary, 0, sizeof(summary));
    strcpy(summary.top_rid, "-");
    summary.restaurants = repository->restaurant_count;
    summary.dishes = repository->dish_count;
    summary.menus = repository->menu_count;
    for (index = 0; index < repository->menu_count; ++index) {
        Menu *menu = &repository->menus[index];
        if (strcmp(menu->status, "DRAFT") == 0
            || strcmp(menu->status, "SCHEDULED") == 0) {
            summary.active += 1;
        }
        if (strcmp(menu->status, "CONFIRMED") == 0) {
            summary.confirmed += 1;
            summary.revenue += menu->total_cents;
            totals[confirmed] = menu->total_cents;
            etas[confirmed] = menu->eta_min;
            confirmed += 1;
        }
    }
    summary.mean_total = confirmed == 0 ? 0 : summary.revenue / confirmed;
    summary.median_total = median_value(totals, confirmed);
    summary.p90_eta = percentile_90(etas, confirmed);
    for (index = 0; index < repository->restaurant_count; ++index) {
        const char *rid = repository->restaurants[index].rid;
        int menu_index;
        int64_t revenue = 0;
        for (menu_index = 0; menu_index < repository->menu_count; ++menu_index) {
            Menu *menu = &repository->menus[menu_index];
            if (strcmp(menu->rid, rid) == 0
                && strcmp(menu->status, "CONFIRMED") == 0) {
                revenue += menu->total_cents;
            }
        }
        if (revenue > summary.top_revenue
            || (revenue == summary.top_revenue && revenue > 0
                && strcmp(rid, summary.top_rid) < 0)) {
            summary.top_revenue = revenue;
            strcpy(summary.top_rid, rid);
        }
    }
    out_add(output, "OK REPORT restaurants=%" PRId64 " dishes=%" PRId64
            " menus=%" PRId64 " active=%" PRId64 " confirmed=%" PRId64
            " revenue_cents=%" PRId64 " mean_total_cents=%" PRId64
            " median_total_cents=%" PRId64 " p90_eta_min=%" PRId64,
            summary.restaurants, summary.dishes, summary.menus,
            summary.active, summary.confirmed, summary.revenue,
            summary.mean_total, summary.median_total, summary.p90_eta);
    out_add(output, "TOP r=%s revenue_cents=%" PRId64,
            summary.top_rid, summary.top_revenue);
}
