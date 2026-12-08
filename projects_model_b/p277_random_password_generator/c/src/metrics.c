#include "common.h"

int met_mean_length(const RecipeList *recipes) {
    if (recipes->count == 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < recipes->count; ++i) {
        total += recipes->items[i].length;
    }
    return total / recipes->count;
}

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int met_median_length(const RecipeList *recipes) {
    if (recipes->count == 0) {
        return 0;
    }
    int lengths[MAX_RECIPES];
    for (int i = 0; i < recipes->count; ++i) {
        lengths[i] = recipes->items[i].length;
    }
    qsort(lengths, (size_t)recipes->count, sizeof(int), compare_int);
    int middle = recipes->count / 2;
    if (recipes->count % 2 == 1) {
        return lengths[middle];
    }
    return (lengths[middle - 1] + lengths[middle]) / 2;
}

int met_max_score(const RecipeList *recipes) {
    int best = 0;
    for (int i = 0; i < recipes->count; ++i) {
        if (recipes->items[i].score > best) {
            best = recipes->items[i].score;
        }
    }
    return best;
}

int met_outlier_count(const RecipeList *recipes) {
    int total = 0;
    for (int i = 0; i < recipes->count; ++i) {
        if (recipes->items[i].generated && recipes->items[i].score == 0) {
            total += 1;
        }
    }
    return total;
}

void met_render_filter(const RecipeList *recipes, Output *out) {
    out_add(out, "FILTER count=%d avg_len=%d median_len=%d max_score=%d",
            recipes->count, met_mean_length(recipes),
            met_median_length(recipes), met_max_score(recipes));
    for (int i = 0; i < recipes->count; ++i) {
        const Recipe *recipe = &recipes->items[i];
        out_add(out, "REC id=%s len=%d classes=%d generated=%d score=%d",
                recipe->rid, recipe->length, dom_class_count(recipe),
                recipe->generated ? 1 : 0, recipe->score);
    }
}

void met_render_rank(const RecipeList *ordered, int total, Output *out) {
    out_add(out, "RANK count=%d total=%d", ordered->count, total);
    for (int i = 0; i < ordered->count; ++i) {
        const Recipe *recipe = &ordered->items[i];
        out_add(out, "TOP rank=%d id=%s score=%d len=%d",
                i + 1, recipe->rid, recipe->score, recipe->length);
    }
}
