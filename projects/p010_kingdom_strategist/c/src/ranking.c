#include "app.h"

int score(const Kingdom *kingdom) {
    int army = 0;
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        army += kingdom->army[index] * UNIT_ATK[index];
    }
    int buildings = 0;
    for (int index = 0; index < BUILDING_COUNT; index += 1) {
        buildings += kingdom->buildings[index] * BUILD_SCORE[index];
    }
    int resources = resource_total(kingdom) / 10;
    int total = army + buildings + resources + kingdom->lands * 50;
    if (kingdom->vassal) {
        total = total / 2;
    }
    return total;
}

static int compare_ranked(const void *left, const void *right) {
    const Kingdom *a = *(const Kingdom *const *)left;
    const Kingdom *b = *(const Kingdom *const *)right;
    int score_a = score(a);
    int score_b = score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->kid, b->kid);
}

int rank_order(App *app, Kingdom **ranked) {
    for (int index = 0; index < app->count; index += 1) {
        ranked[index] = &app->kingdoms[index];
    }
    qsort(ranked, (size_t)app->count, sizeof(Kingdom *), compare_ranked);
    return app->count;
}
