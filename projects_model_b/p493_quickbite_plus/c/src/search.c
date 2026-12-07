#include "common.h"

static int compare_id(const char *left, const char *right) {
    int order = strcmp(left, right);
    return order < 0 ? -1 : (order > 0 ? 1 : 0);
}

static int64_t sort_key(const Dish *dish, SortKind kind) {
    if (kind == SORT_RATING) return dish->rating;
    if (kind == SORT_PRICE) return dish->price;
    if (kind == SORT_PREP) return dish->prep;
    return dom_value(dish);
}

static int dish_before(const Dish *left, const Dish *right, const FilterSpec *spec) {
    if (spec->sort_kind == SORT_ID) {
        int order = compare_id(left->id, right->id);
        return spec->descending ? order > 0 : order < 0;
    }
    const int64_t left_key = sort_key(left, spec->sort_kind);
    const int64_t right_key = sort_key(right, spec->sort_kind);
    if (left_key != right_key) {
        return spec->descending ? left_key > right_key : left_key < right_key;
    }
    return compare_id(left->id, right->id) < 0;
}

static int plan_before(const Dish *left, const Dish *right) {
    const int64_t left_value = dom_value(left);
    const int64_t right_value = dom_value(right);
    if (left_value != right_value) return left_value > right_value;
    if (left->rating != right->rating) return left->rating > right->rating;
    if (left->price != right->price) return left->price < right->price;
    if (left->prep != right->prep) return left->prep < right->prep;
    return compare_id(left->id, right->id) < 0;
}

static void insertion_sort(Dish *rows, size_t count, const FilterSpec *spec) {
    for (size_t index = 1; index < count; ++index) {
        Dish key = rows[index];
        size_t pos = index;
        while (pos > 0 && dish_before(&key, &rows[pos - 1], spec)) {
            rows[pos] = rows[pos - 1];
            --pos;
        }
        rows[pos] = key;
    }
}

int srch_filter(Registry *reg, const FilterSpec *spec, DishVec *out) {
    out->rows = NULL;
    out->count = 0;
    out->cap = 0;
    if (reg->dishes.count == 0) return 1;
    Dish *rows = (Dish *)malloc(reg->dishes.count * sizeof(Dish));
    if (rows == NULL) return 0;
    for (size_t index = 0; index < reg->dishes.count; ++index) {
        const Dish *dish = &reg->dishes.rows[index];
        if (dish->price > spec->max_price || dish->rating < spec->min_rating ||
            dish->active != spec->active) {
            continue;
        }
        if (spec->has_cuisine && strcmp(dish->cuisine, spec->cuisine) != 0) continue;
        if (spec->has_diet && strcmp(dish->diet, spec->diet) != 0) continue;
        rows[out->count++] = *dish;
    }
    insertion_sort(rows, out->count, spec);
    out->rows = rows;
    out->cap = reg->dishes.count;
    return 1;
}

static int already_chosen(const DishVec *chosen, const char *id) {
    for (size_t index = 0; index < chosen->count; ++index) {
        if (strcmp(chosen->rows[index].id, id) == 0) return 1;
    }
    return 0;
}

int srch_plan(Registry *reg, int64_t budget, int64_t count, int has_cuisine,
              const char *cuisine, int has_diet, const char *diet, int64_t fee,
              DishVec *out, int64_t *spend, int64_t *value) {
    out->rows = NULL;
    out->count = 0;
    out->cap = 0;
    *spend = 0;
    *value = 0;
    size_t candidate_count = 0;
    Dish *candidates = NULL;
    if (reg->dishes.count > 0) {
        candidates = (Dish *)malloc(reg->dishes.count * sizeof(Dish));
        if (candidates == NULL) return 0;
    }
    for (size_t index = 0; index < reg->dishes.count; ++index) {
        const Dish *dish = &reg->dishes.rows[index];
        if (dish->active != 1) continue;
        if (has_cuisine && strcmp(dish->cuisine, cuisine) != 0) continue;
        if (has_diet && strcmp(dish->diet, diet) != 0) continue;
        candidates[candidate_count++] = *dish;
    }
    if (candidate_count > 0) {
        out->rows = (Dish *)malloc((size_t)count * sizeof(Dish));
        if (out->rows == NULL) {
            free(candidates);
            return 0;
        }
        out->cap = (size_t)count;
    }
    int64_t remaining = budget - fee;
    for (int64_t picked = 0; picked < count; ++picked) {
        int best = -1;
        for (size_t index = 0; index < candidate_count; ++index) {
            const Dish *dish = &candidates[index];
            if (dish->price > remaining || already_chosen(out, dish->id)) continue;
            if (best < 0 || plan_before(dish, &candidates[(size_t)best])) {
                best = (int)index;
            }
        }
        if (best < 0) break;
        Dish chosen = candidates[(size_t)best];
        out->rows[out->count++] = chosen;
        remaining -= chosen.price;
        *spend += chosen.price;
        *value += dom_value(&chosen);
    }
    free(candidates);
    return 1;
}

void srch_free(DishVec *vec) {
    free(vec->rows);
    vec->rows = NULL;
    vec->count = 0;
    vec->cap = 0;
}
