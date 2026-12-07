#include "app.h"

void sort_values(long long *values, int count) {
    for (int i = 1; i < count; i++) {
        long long key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
}

long long integer_median(long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    sort_values(values, count);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int hunted_bounties(const World *w, long long *out) {
    Monster hunted[MAX_CAPACITY];
    int count = hunted_roster(w, hunted);
    for (int i = 0; i < count; i++) {
        out[i] = bounty_of(&hunted[i]);
    }
    return count;
}

long long mean_active_hp(const World *w) {
    int count = active_count(w);
    if (count == 0) {
        return 0;
    }
    return active_hp_total(w) / (long long)count;
}

void print_stats(const World *w) {
    long long bounties[MAX_CAPACITY];
    int hunted = hunted_bounties(w, bounties);
    long long median = integer_median(bounties, hunted);
    printf("STATS active=%d hunted=%d escaped=%d reward=%lld damage=%lld tracks=%d undos=%d "
           "avg_hp=%lld median_bounty=%lld max_threat=%d\n",
           active_count(w), w->hunted, w->escaped, w->total_reward, w->total_damage, w->tracks,
           w->undos, mean_active_hp(w), median, max_active_threat(w));
}

void handle_stats(World *w, char **tokens, int ntok) {
    (void)tokens;
    if (ntok != 1) {
        print_err("ARGS");
        return;
    }
    print_stats(w);
}
