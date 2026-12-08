#include "common.h"

static int compare_attack_value(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int compare_leader(const void *left, const void *right) {
    const Ship *a = (const Ship *)left;
    const Ship *b = (const Ship *)right;
    if (a->attack != b->attack) return a->attack > b->attack ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

static int64_t median_attack(int64_t *values, int count) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_attack_value);
    int mid = count / 2;
    if (count % 2 == 1) return values[mid];
    return (values[mid - 1] + values[mid]) / 2;
}

void met_report(const Registry *reg, const Engine *engine) {
    Ship ships[MAX_SHIPS];
    reg_export(reg, ships);
    int64_t ready, deployed, destroyed, damaged;
    reg_counts(reg, &ready, &deployed, &destroyed, &damaged);
    int64_t attacks[MAX_SHIPS];
    int64_t total = 0, maximum = 0;
    for (int i = 0; i < reg->count; ++i) {
        attacks[i] = ships[i].attack;
        total += ships[i].attack;
        if (ships[i].attack > maximum) maximum = ships[i].attack;
    }
    int64_t mean = reg->count == 0 ? 0 : total / reg->count;
    int64_t outliers = 0;
    for (int i = 0; i < reg->count; ++i) if (attacks[i] > mean * 2) outliers++;
    printf("FLEET ships=%d ready=%" PRId64 " deployed=%" PRId64 " destroyed=%" PRId64
           " damaged=%" PRId64 " funds=%" PRId64 " fuel=%" PRId64 " turn=%" PRId64 "\n",
           reg->count, ready, deployed, destroyed, damaged, engine->funds, engine->fuel, engine->turn);
    printf("STATS totalAttack=%" PRId64 " meanAttack=%" PRId64 " medianAttack=%" PRId64
           " maxAttack=%" PRId64 " outliers=%" PRId64 "\n",
           total, mean, median_attack(attacks, reg->count), maximum, outliers);
    qsort(ships, (size_t)reg->count, sizeof(Ship), compare_leader);
    printf("TOP ");
    if (reg->count == 0) printf("-");
    for (int i = 0; i < reg->count && i < 3; ++i) {
        if (i > 0) printf(" ");
        printf("%s:%" PRId64, ships[i].ident, ships[i].attack);
    }
    printf("\n");
}
