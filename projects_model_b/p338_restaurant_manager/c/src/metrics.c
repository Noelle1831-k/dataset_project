#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    int index;
    int64_t total = 0;
    if (count == 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total / count;
}

static int number_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left, b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_median(const int64_t *values, int count) {
    int64_t copy[MAX_MENU];
    int index;
    if (count == 0) return 0;
    for (index = 0; index < count; ++index) copy[index] = values[index];
    qsort(copy, (size_t)count, sizeof(copy[0]), number_compare);
    if (count % 2 == 1) return copy[count / 2];
    return (copy[count / 2 - 1] + copy[count / 2]) / 2;
}

StatusCode met_summary(const Game *game, char *out, size_t cap) {
    int64_t prices[MAX_MENU], qualities[MAX_MENU];
    int index;
    for (index = 0; index < game->reg.menu_n; ++index) {
        prices[index] = game->reg.menu[index].price;
        qualities[index] = game->reg.menu[index].quality;
    }
    snprintf(out, cap, "REPORT mode=summary tick=%" PRId64 " budget=%" PRId64
             " reputation=%" PRId64 " staff=%d menu=%d served=%" PRId64
             " turned=%" PRId64 " revenue=%" PRId64 " cost=%" PRId64
             " profit=%" PRId64 " mean_price=%" PRId64 " median_price=%" PRId64
             " mean_quality=%" PRId64,
             game->tick, game->budget, game->reputation, game->reg.staff_n,
             game->reg.menu_n, game->served, game->turned, game->revenue,
             game->cost, game->revenue - game->cost, met_mean(prices, game->reg.menu_n),
             met_median(prices, game->reg.menu_n), met_mean(qualities, game->reg.menu_n));
    return ST_OK;
}

StatusCode met_top(const Game *game, const char *key, int limit, char *out, size_t cap) {
    Ranking rows;
    StatusCode status = srch_top(&game->reg, key, limit, &rows);
    size_t used;
    int index;
    if (status != ST_OK) return status;
    used = (size_t)snprintf(out, cap, "REPORT mode=top key=%s n=%d items=", key, rows.n);
    if (rows.n == 0) {
        snprintf(out + used, cap - used, "-");
        return ST_OK;
    }
    for (index = 0; index < rows.n; ++index) {
        used += (size_t)snprintf(out + used, cap - used, "%s%s:%" PRId64,
                                 index ? "," : "", rows.ids[index], rows.vals[index]);
    }
    return ST_OK;
}

StatusCode met_filter(const Game *game, const char *kind, int64_t low, int64_t high, char *out, size_t cap) {
    char ids[MAX_MENU][16];
    int count = 0, index;
    size_t used;
    StatusCode status;
    if (strcmp(kind, "menu") == 0) status = srch_filter_menu(&game->reg, low, high, ids, &count);
    else if (strcmp(kind, "staff") == 0) status = srch_filter_staff(&game->reg, low, high, ids, &count);
    else return ST_BAD_ARG;
    if (status != ST_OK) return status;
    used = (size_t)snprintf(out, cap, "REPORT mode=filter kind=%s count=%d ids=", kind, count);
    if (count == 0) {
        snprintf(out + used, cap - used, "-");
        return ST_OK;
    }
    for (index = 0; index < count; ++index) {
        used += (size_t)snprintf(out + used, cap - used, "%s%s", index ? "," : "", ids[index]);
    }
    return ST_OK;
}
