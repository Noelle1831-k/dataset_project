#include "app.h"

long long building_base(const char *kind) {
    const long long *out = yield_of(kind);
    if (out == NULL) {
        return 0;
    }
    long long value = 2 * out[0] + 2 * out[1] + 2 * out[2];
    value += 5 * out[3] + 3 * out[4] + 4 * out[5];
    return value;
}

long long score_building(const Building *building) {
    long long base = building_base(building->kind);
    return base * building->level + 3 * building->level * building->level;
}

static int compare_rank(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    long long score_a = score_building(a);
    long long score_b = score_building(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

int collect_ranked(const Kingdom *kingdom, Building *rows, int max) {
    int count = kingdom->count;
    if (count > max) {
        count = max;
    }
    int i = 0;
    while (i < count) {
        rows[i] = kingdom->buildings[i];
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Building), compare_rank);
    return count;
}

void print_rank(const Kingdom *kingdom, long long limit, Scorer scorer) {
    Building rows[MAX_BUILDINGS];
    int count = collect_ranked(kingdom, rows, MAX_BUILDINGS);
    int shown = 0;
    int i = 0;
    while (i < count && (long long)shown < limit) {
        shown += 1;
        printf("RANK %d %s %s L%lld score=%lld\n", shown, rows[i].name, rows[i].kind,
               rows[i].level, scorer(&rows[i]));
        i += 1;
    }
    printf("END shown=%d total=%d\n", shown, count);
}

long long kingdom_score(const Kingdom *kingdom, Scorer scorer) {
    long long total = kingdom->gold + 2 * kingdom->food + 2 * kingdom->stone;
    total += 10 * kingdom->prestige + 4 * kingdom->defense + 3 * kingdom->army;
    int i = 0;
    while (i < kingdom->count) {
        total += scorer(&kingdom->buildings[i]);
        i += 1;
    }
    return total;
}
