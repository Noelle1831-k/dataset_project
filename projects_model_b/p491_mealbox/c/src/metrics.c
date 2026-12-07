#include "common.h"

static int integer_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

void met_init_result(CommandResult *result) {
    result->status = ST_OK;
    result->line_count = 0;
}

void met_error_result(CommandResult *result, StatusCode status) {
    result->status = status;
    result->line_count = 0;
}

void met_add_line(CommandResult *result, const char *line) {
    if (result->line_count >= MAX_RESULT_LINES) {
        return;
    }
    strncpy(result->lines[result->line_count], line, LINE_LEN - 1);
    result->lines[result->line_count][LINE_LEN - 1] = '\0';
    result->line_count++;
}

void met_menu_stats(int64_t *prices, int count, MenuStats *stats) {
    stats->count = count;
    stats->total = 0;
    stats->average = 0;
    stats->median = 0;
    if (count == 0) {
        return;
    }
    qsort(prices, (size_t)count, sizeof(int64_t), integer_compare);
    for (int index = 0; index < count; index++) {
        stats->total += prices[index];
    }
    stats->average = stats->total / count;
    int middle = count / 2;
    if (count % 2 == 1) {
        stats->median = prices[middle];
    } else {
        stats->median = (prices[middle - 1] + prices[middle]) / 2;
    }
}

void met_render_register(char *line, const Subscriber *user) {
    snprintf(line, LINE_LEN, "OK REGISTERED %s plan=%s capacity=%lld budget=%lld zip=%lld",
             user->uid, dom_plan_name(user->plan), (long long)dom_plan_capacity(user->plan),
             (long long)dom_plan_budget(user->plan), (long long)user->zipcode);
}

void met_render_item(char *line, const MenuItem *item) {
    snprintf(line, LINE_LEN, "OK ITEM %s restaurant=%s price=%lld prep=%lld slots=%lld",
             item->item_id, item->restaurant, (long long)item->price,
             (long long)item->prep, (long long)item->slots);
}

void met_render_basket(char *line, const char *verb, const Subscriber *user, const char *item_id, int64_t qty, int64_t meals, int64_t subtotal) {
    snprintf(line, LINE_LEN, "OK %s %s item=%s qty=%lld meals=%lld/%lld subtotal=%lld/%lld",
             verb, user->uid, item_id, (long long)qty, (long long)meals,
             (long long)dom_plan_capacity(user->plan), (long long)subtotal,
             (long long)dom_plan_budget(user->plan));
}

void met_render_schedule(char *line, const Subscriber *user, int64_t fee, int64_t subtotal) {
    snprintf(line, LINE_LEN, "OK SCHEDULE %s day=%lld window=%lld fee=%lld total=%lld subtotal=%lld",
             user->uid, (long long)user->day, (long long)user->window, (long long)fee,
             (long long)(subtotal + fee), (long long)subtotal);
}

void met_render_rollback(char *line, const Subscriber *user, int64_t meals, int64_t subtotal) {
    snprintf(line, LINE_LEN, "OK ROLLBACK %s version=%lld meals=%lld subtotal=%lld day=%lld window=%lld",
             user->uid, (long long)user->version, (long long)meals, (long long)subtotal,
             (long long)user->day, (long long)user->window);
}

void met_render_leaderboard(CommandResult *result, const RestaurantScore *rows, int count, const MenuStats *stats) {
    int64_t total_qty = 0;
    int64_t total_revenue = 0;
    for (int index = 0; index < count; index++) {
        char line[LINE_LEN];
        snprintf(line, LINE_LEN, "TOP %d|%s|qty=%lld|revenue=%lld", index + 1,
                 rows[index].restaurant, (long long)rows[index].qty, (long long)rows[index].revenue);
        met_add_line(result, line);
        total_qty += rows[index].qty;
        total_revenue += rows[index].revenue;
    }
    char summary[LINE_LEN];
    snprintf(summary, LINE_LEN, "STATS items=%lld qty=%lld revenue=%lld avg_price=%lld median_price=%lld",
             (long long)stats->count, (long long)total_qty, (long long)total_revenue,
             (long long)stats->average, (long long)stats->median);
    met_add_line(result, summary);
}
