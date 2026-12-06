#include "app.h"

#define AFFINITY_POINTS 400
#define QUALITY_FACTOR 10
#define WALLET_POINTS 300
#define WALLET_PENALTY_DIV 100
#define SPEED_POINTS 200
#define SPEED_DIV 5

int wallet_points(int price, int budget) {
    if (price <= budget) {
        return WALLET_POINTS;
    }
    int over = price - budget;
    int penalty = (over * 3) / WALLET_PENALTY_DIV;
    int points = WALLET_POINTS - penalty;
    if (points < 0) {
        return 0;
    }
    return points;
}

int speed_points(int prep) {
    int points = SPEED_POINTS - prep / SPEED_DIV;
    if (points < 0) {
        return 0;
    }
    return points;
}

void cuisine_of(Store *store, const Dish *dish, char *out, size_t cap) {
    Restaurant *house = store_restaurant(store, dish->rid);
    if (house == NULL) {
        snprintf(out, cap, "%s", "");
        return;
    }
    snprintf(out, cap, "%s", house->cuisine);
}

int recommend_score(Store *store, const User *user, const Dish *dish) {
    char cuisine[32];
    cuisine_of(store, dish, cuisine, sizeof(cuisine));
    int affinity = 0;
    if (strcmp(cuisine, user->cuisine) == 0) {
        affinity = AFFINITY_POINTS;
    }
    int quality = dish->score * QUALITY_FACTOR;
    int wallet = wallet_points(dish->price, user->budget);
    int speed = speed_points(dish->prep);
    return affinity + quality + wallet + speed;
}

int better_menu(const Dish *left, const Dish *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->price != right->price) {
        return left->price < right->price;
    }
    return strcmp(left->did, right->did) < 0;
}

int better_kit(const Dish *left, const Dish *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->prep != right->prep) {
        return left->prep < right->prep;
    }
    return strcmp(left->did, right->did) < 0;
}

void stable_dishes(Dish *items, int count, int (*better)(const Dish *, const Dish *)) {
    int index = 1;
    while (index < count) {
        Dish current = items[index];
        int scan = index - 1;
        while (scan >= 0 && better(&current, &items[scan])) {
            items[scan + 1] = items[scan];
            scan -= 1;
        }
        items[scan + 1] = current;
        index += 1;
    }
}

int better_recommend(const RecommendRow *left, const RecommendRow *right) {
    if (left->total != right->total) {
        return left->total > right->total;
    }
    if (left->dish.score != right->dish.score) {
        return left->dish.score > right->dish.score;
    }
    if (left->dish.price != right->dish.price) {
        return left->dish.price < right->dish.price;
    }
    return strcmp(left->dish.did, right->dish.did) < 0;
}

int rank_recommend(Store *store, const User *user, RecommendRow *rows) {
    int count = store->dish_count;
    for (int index = 0; index < count; index += 1) {
        rows[index].dish = store->dishes[index];
        rows[index].total = recommend_score(store, user, &store->dishes[index]);
    }
    int index = 1;
    while (index < count) {
        RecommendRow current = rows[index];
        int scan = index - 1;
        while (scan >= 0 && better_recommend(&current, &rows[scan])) {
            rows[scan + 1] = rows[scan];
            scan -= 1;
        }
        rows[scan + 1] = current;
        index += 1;
    }
    return count;
}

void plan_kit(Store *store, int weeks, int budget, KitPlan *plan) {
    static Dish pool[MAX_ITEMS];
    plan->count = 0;
    plan->spend = 0;
    plan->score_sum = 0;
    int count = store->dish_count;
    for (int index = 0; index < count; index += 1) {
        pool[index] = store->dishes[index];
    }
    stable_dishes(pool, count, better_kit);
    int limit = weeks * 4;
    int cursor = 0;
    while (cursor < count) {
        if (plan->count >= limit) {
            break;
        }
        Dish dish = pool[cursor];
        cursor += 1;
        int line_total = dish.price * weeks;
        if (plan->spend + line_total > budget) {
            continue;
        }
        KitPick *pick = &plan->picks[plan->count];
        pick->dish = dish;
        pick->qty = weeks;
        pick->line_total = line_total;
        plan->count += 1;
        plan->spend += line_total;
        plan->score_sum += dish.score * weeks;
    }
}
