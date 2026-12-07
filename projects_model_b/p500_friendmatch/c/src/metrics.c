#include "common.h"
static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}
static int cmp_interest(const void *left, const void *right) {
    const InterestCount *a = (const InterestCount *)left;
    const InterestCount *b = (const InterestCount *)right;
    if (a->count != b->count) return a->count > b->count ? -1 : 1;
    return strcmp(a->name, b->name);
}
void met_compute(const Registry *reg, Metrics *metrics) {
    Profile active[FM_MAX_PROFILES];
    int active_count = reg_active(reg, active, FM_MAX_PROFILES);
    int ages[FM_MAX_PROFILES];
    long total = 0;
    for (int index = 0; index < active_count; index++) {
        ages[index] = active[index].age;
        total += active[index].age;
    }
    qsort(ages, (size_t)active_count, sizeof(int), cmp_int);
    metrics->profiles = reg_count(reg);
    metrics->active = active_count;
    metrics->mean_age = active_count == 0 ? 0 : (int)(total / active_count);
    metrics->median_age = active_count == 0 ? 0 : ages[(active_count - 1) / 2];
    metrics->cities = reg_distinct_cities(reg);
    metrics->top_count = 0;
    InterestCount *counts = (InterestCount *)calloc(FM_MAX_PROFILES * FM_MAX_INTERESTS, sizeof(InterestCount));
    if (counts == NULL) return;
    int distinct = 0;
    for (int index = 0; index < active_count; index++) {
        for (int item = 0; item < active[index].interest_count; item++) {
            int slot = -1;
            for (int prior = 0; prior < distinct; prior++) {
                if (strcmp(counts[prior].name, active[index].interests[item]) == 0) { slot = prior; break; }
            }
            if (slot < 0) {
                slot = distinct++;
                dom_set_text(counts[slot].name, FM_MAX_WORD, active[index].interests[item]);
            }
            counts[slot].count++;
        }
    }
    qsort(counts, (size_t)distinct, sizeof(InterestCount), cmp_interest);
    metrics->top_count = distinct > 3 ? 3 : distinct;
    for (int index = 0; index < metrics->top_count; index++) metrics->top[index] = counts[index];
    free(counts);
}
void met_print_matches(const MatchRow *rows, int count, int limit) {
    int shown = count < limit ? count : limit;
    printf("MATCH %d\n", shown);
    for (int index = 0; index < shown; index++) {
        printf("RANK %d %s %d %d\n", index + 1, rows[index].pid, rows[index].score, rows[index].shared);
    }
}
void met_print_filter(const Profile *profiles, int count) {
    printf("FILTER %d\n", count);
    for (int index = 0; index < count; index++) {
        printf("PROFILE %s %d %s %d\n", profiles[index].pid, profiles[index].age,
               profiles[index].city, profiles[index].interest_count);
    }
}
void met_print_report(const Metrics *metrics) {
    printf("PROFILES %d\nACTIVE %d\nMEAN_AGE %d\nMEDIAN_AGE %d\nCITIES %d\n",
           metrics->profiles, metrics->active, metrics->mean_age, metrics->median_age, metrics->cities);
    printf("TOP_INTERESTS ");
    if (metrics->top_count == 0) { printf("NONE\n"); return; }
    for (int index = 0; index < metrics->top_count; index++) {
        if (index > 0) printf(",");
        printf("%s:%d", metrics->top[index].name, metrics->top[index].count);
    }
    printf("\n");
}
