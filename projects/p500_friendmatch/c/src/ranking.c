#include "app.h"

int compatibility_score(const Profile *target, const Profile *candidate,
                        int shared) {
    int score = shared * 50;
    score += same_city_count(target, candidate) * 20;
    int gap = age_gap(target, candidate);
    if (gap < 20) {
        score += 20 - gap;
    }
    return score;
}

static int compare_matches(const void *left, const void *right) {
    const MatchResult *a = (const MatchResult *)left;
    const MatchResult *b = (const MatchResult *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->shared != b->shared) {
        return a->shared > b->shared ? -1 : 1;
    }
    if (a->age_gap != b->age_gap) {
        return a->age_gap < b->age_gap ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_search(const void *left, const void *right) {
    const SearchResult *a = (const SearchResult *)left;
    const SearchResult *b = (const SearchResult *)right;
    if (a->shared != b->shared) {
        return a->shared > b->shared ? -1 : 1;
    }
    if (a->age != b->age) {
        return a->age < b->age ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_matches(const Store *store, const Profile *target, int limit,
                 MatchResult *out, int cap) {
    const Profile *profiles[MAX_PROFILES];
    int total = store_sorted(store, profiles, MAX_PROFILES);
    int count = 0;
    for (int i = 0; i < total && count < cap; i += 1) {
        if (strcmp(profiles[i]->id, target->id) == 0) {
            continue;
        }
        int shared = common_interest_count(profiles[i], (char (*)[TAG_LEN + 1])
                                           target->interests,
                                           target->interest_count);
        MatchResult row;
        snprintf(row.id, sizeof(row.id), "%s", profiles[i]->id);
        row.score = compatibility_score(target, profiles[i], shared);
        row.shared = shared;
        row.same_city = same_city_count(target, profiles[i]);
        row.age_gap = age_gap(target, profiles[i]);
        out[count] = row;
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(MatchResult), compare_matches);
    if (count > limit) {
        count = limit;
    }
    return count;
}

void rank_search(SearchResult *rows, int count) {
    qsort(rows, (size_t)count, sizeof(SearchResult), compare_search);
}
