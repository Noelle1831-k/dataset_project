#include "common.h"

static int score_compare(const void *left_ptr, const void *right_ptr) {
    const RestaurantScore *left = (const RestaurantScore *)left_ptr;
    const RestaurantScore *right = (const RestaurantScore *)right_ptr;
    if (left->qty != right->qty) {
        return left->qty > right->qty ? -1 : 1;
    }
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue ? -1 : 1;
    }
    return strcmp(left->restaurant, right->restaurant);
}

static int item_compare(const void *left_ptr, const void *right_ptr) {
    const MenuItem *left = (const MenuItem *)left_ptr;
    const MenuItem *right = (const MenuItem *)right_ptr;
    if (left->price != right->price) {
        return left->price < right->price ? -1 : 1;
    }
    return strcmp(left->item_id, right->item_id);
}

int srch_rank(const Registry *registry, RestaurantScore *rows, int capacity) {
    int count = 0;
    for (int user_index = 0; user_index < registry->user_count; user_index++) {
        const Subscriber *user = &registry->users[user_index];
        for (int selected = 0; selected < user->sel_count; selected++) {
            int item_index = user->item_index[selected];
            if (item_index < 0 || item_index >= registry->item_count) {
                continue;
            }
            const MenuItem *item = &registry->items[item_index];
            int found = -1;
            for (int row = 0; row < count; row++) {
                if (strcmp(rows[row].restaurant, item->restaurant) == 0) {
                    found = row;
                    break;
                }
            }
            if (found < 0) {
                if (count >= capacity) {
                    continue;
                }
                found = count++;
                strncpy(rows[found].restaurant, item->restaurant, CODE_LEN - 1);
                rows[found].restaurant[CODE_LEN - 1] = '\0';
                rows[found].qty = 0;
                rows[found].revenue = 0;
            }
            rows[found].qty += user->quantity[selected];
            rows[found].revenue += item->price * user->quantity[selected];
        }
    }
    qsort(rows, (size_t)count, sizeof(RestaurantScore), score_compare);
    return count;
}

int srch_filter_items(const Registry *registry, int64_t max_price, int64_t min_prep, MenuItem *out, int capacity) {
    int count = 0;
    for (int index = 0; index < registry->item_count; index++) {
        const MenuItem *item = &registry->items[index];
        if (item->price <= max_price && item->prep >= min_prep && count < capacity) {
            out[count] = *item;
            count++;
        }
    }
    qsort(out, (size_t)count, sizeof(MenuItem), item_compare);
    return count;
}

void srch_leaderboard(const Registry *registry, int64_t k, CommandResult *result) {
    met_init_result(result);
    RestaurantScore rows[MAX_ITEMS];
    int count = srch_rank(registry, rows, MAX_ITEMS);
    if (count == 0) {
        met_error_result(result, ST_EMPTY);
        return;
    }
    if (k < count) {
        count = (int)k;
    }
    MenuItem catalog[MAX_ITEMS];
    int catalog_count = srch_filter_items(registry, 10000, 0, catalog, MAX_ITEMS);
    int64_t prices[MAX_ITEMS];
    for (int index = 0; index < catalog_count; index++) {
        prices[index] = catalog[index].price;
    }
    MenuStats stats;
    met_menu_stats(prices, catalog_count, &stats);
    met_render_leaderboard(result, rows, count, &stats);
}
