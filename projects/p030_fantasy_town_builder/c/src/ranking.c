#include "app.h"

int ranking_adjacent(int left, int right) {
    int difference = left - right;
    if (difference < 0) {
        difference = -difference;
    }
    if (difference == 1) {
        return 1;
    }
    return (left == 1 && right == MAX_SLOTS) ||
           (right == 1 && left == MAX_SLOTS);
}

int ranking_score(const Town *town, const Building *item) {
    const TypeInfo *info = type_by_index(item->type);
    int score = info->score + item->level * 10;
    int index = 0;
    while (index < town->count) {
        const Building *other = &town->buildings[index];
        if (other->id != item->id && other->type == 4 &&
            ranking_adjacent(item->slot, other->slot)) {
            score += 8;
        }
        index += 1;
    }
    return score;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return a->id - b->id;
}

int ranking_rows(const Town *town, int limit, RankRow *rows, int capacity) {
    int count = 0;
    int index = 0;
    while (index < town->count && count < capacity) {
        rows[count].id = town->buildings[index].id;
        rows[count].score = ranking_score(town, &town->buildings[index]);
        count += 1;
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    if (count > limit) {
        count = limit;
    }
    return count;
}

int ranking_best(const Town *town) {
    RankRow rows[MAX_BUILDINGS];
    int count = ranking_rows(town, 1, rows, MAX_BUILDINGS);
    if (count == 0) {
        return 0;
    }
    return rows[0].score;
}
