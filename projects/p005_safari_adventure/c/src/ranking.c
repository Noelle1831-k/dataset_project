#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Animal *a = (const Animal *)left;
    const Animal *b = (const Animal *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->rarity != b->rarity) {
        return b->rarity - a->rarity;
    }
    return strcmp(a->id, b->id);
}

int rank_animals(const Engine *engine, Animal *out, int limit) {
    int count = engine->animal_count;
    if (count > MAX_ANIMALS) {
        count = MAX_ANIMALS;
    }
    for (int index = 0; index < count; index += 1) {
        out[index] = engine->animals[index];
    }
    qsort(out, (size_t)count, sizeof(Animal), compare_rank);
    int take = limit;
    if (take > count) {
        take = count;
    }
    return take;
}

int best_score(const Engine *engine) {
    int top = 0;
    bool first = true;
    for (int index = 0; index < engine->animal_count; index += 1) {
        if (first || engine->animals[index].score > top) {
            top = engine->animals[index].score;
            first = false;
        }
    }
    return top;
}
