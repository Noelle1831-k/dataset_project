#include "app.h"

int common_interest_count(const Profile *profile, char tags[][TAG_LEN + 1],
                          int tag_count) {
    int count = 0;
    for (int i = 0; i < tag_count; i += 1) {
        if (contains_interest(profile, tags[i])) {
            count += 1;
        }
    }
    return count;
}

int same_city_count(const Profile *left, const Profile *right) {
    return strcmp(left->city, right->city) == 0 ? 1 : 0;
}

int age_gap(const Profile *left, const Profile *right) {
    int gap = left->age - right->age;
    return gap < 0 ? -gap : gap;
}

int search_candidates(const Store *store, char tags[][TAG_LEN + 1],
                      int tag_count, int min_age, int max_age,
                      SearchResult *out, int cap) {
    const Profile *profiles[MAX_PROFILES];
    int total = store_sorted(store, profiles, MAX_PROFILES);
    int count = 0;
    for (int i = 0; i < total && count < cap; i += 1) {
        if (profiles[i]->age < min_age || profiles[i]->age > max_age) {
            continue;
        }
        int shared = common_interest_count(profiles[i], tags, tag_count);
        if (shared == 0) {
            continue;
        }
        snprintf(out[count].id, sizeof(out[count].id), "%s", profiles[i]->id);
        out[count].age = profiles[i]->age;
        snprintf(out[count].city, sizeof(out[count].city), "%s", profiles[i]->city);
        out[count].shared = shared;
        count += 1;
    }
    return count;
}
