#include "app.h"

int menu_lines(Store *store, const char *rid, int max_price, int limit, char (*lines)[MAX_LINE]) {
    static Dish pool[MAX_ITEMS];
    int count = 0;
    for (int index = 0; index < store->dish_count; index += 1) {
        Dish *dish = &store->dishes[index];
        if (strcmp(dish->rid, rid) != 0) {
            continue;
        }
        if (dish->price > max_price) {
            continue;
        }
        pool[count] = *dish;
        count += 1;
    }
    stable_dishes(pool, count, better_menu);
    int written = 0;
    for (int index = 0; index < count && index < limit; index += 1) {
        Dish *dish = &pool[index];
        snprintf(lines[written], MAX_LINE, "DISH %s %s %s %d %d %d",
                 dish->did, dish->rid, dish->name, dish->price, dish->score, dish->prep);
        written += 1;
    }
    return written;
}

int recommend_lines(Store *store, const User *user, int k, char (*lines)[MAX_LINE]) {
    static RecommendRow rows[MAX_ITEMS];
    int count = rank_recommend(store, user, rows);
    int written = 0;
    for (int index = 0; index < count; index += 1) {
        if (written >= k) {
            break;
        }
        RecommendRow *entry = &rows[index];
        snprintf(lines[written], MAX_LINE, "REC %s %d %d %d", entry->dish.did, entry->total,
                 entry->dish.price, entry->dish.score);
        written += 1;
    }
    return written;
}

int kit_lines(Store *store, int weeks, int budget, char (*lines)[MAX_LINE]) {
    static KitPlan plan;
    plan_kit(store, weeks, budget, &plan);
    int written = 0;
    for (int index = 0; index < plan.count; index += 1) {
        KitPick *pick = &plan.picks[index];
        snprintf(lines[written], MAX_LINE, "ITEM %s %d %d", pick->dish.did, pick->qty, pick->line_total);
        written += 1;
    }
    snprintf(lines[written], MAX_LINE, "END %d %d %d", plan.count, plan.spend, plan.score_sum);
    written += 1;
    return written;
}
