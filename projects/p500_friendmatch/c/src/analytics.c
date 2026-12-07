#include "app.h"

void compute_stats(const Store *store, char *out, size_t out_size) {
    if (store->count == 0) {
        snprintf(out, out_size,
                 "STATS users=0 avg_age=0 avg_interests=0 cities=0 "
                 "top_interest=- top_count=0");
        return;
    }
    int users = store->count;
    int total_age = 0;
    int total_interests = 0;
    char cities[MAX_PROFILES][WORD_LEN + 1];
    int city_count = 0;
    for (int i = 0; i < users; i += 1) {
        const Profile *profile = &store->items[i];
        total_age += profile->age;
        total_interests += profile->interest_count;
        int found = 0;
        for (int j = 0; j < city_count; j += 1) {
            if (strcmp(cities[j], profile->city) == 0) {
                found = 1;
                break;
            }
        }
        if (!found && city_count < MAX_PROFILES) {
            snprintf(cities[city_count], WORD_LEN + 1, "%s", profile->city);
            city_count += 1;
        }
    }
    char top_interest[TAG_LEN + 1] = "-";
    int top_count = 0;
    for (int i = 0; i < users; i += 1) {
        const Profile *profile = &store->items[i];
        for (int j = 0; j < profile->interest_count; j += 1) {
            const char *tag = profile->interests[j];
            int count = 0;
            for (int k = 0; k < users; k += 1) {
                if (contains_interest(&store->items[k], tag)) {
                    count += 1;
                }
            }
            if (count > top_count ||
                (count == top_count &&
                 (strcmp(top_interest, "-") == 0 || strcmp(tag, top_interest) < 0))) {
                snprintf(top_interest, TAG_LEN + 1, "%s", tag);
                top_count = count;
            }
        }
    }
    snprintf(out, out_size,
             "STATS users=%d avg_age=%d avg_interests=%d cities=%d "
             "top_interest=%s top_count=%d",
             users, total_age / users, total_interests / users,
             city_count, top_interest, top_count);
}
