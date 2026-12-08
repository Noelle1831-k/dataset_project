#include "common.h"

static int compare_ranked(const void *left, const void *right) {
    const CharacterClass *a = (const CharacterClass *)left;
    const CharacterClass *b = (const CharacterClass *)right;
    int64_t left_score = dom_score(a);
    int64_t right_score = dom_score(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_candidates(const void *left, const void *right) {
    const CharacterClass *a = (const CharacterClass *)left;
    const CharacterClass *b = (const CharacterClass *)right;
    int64_t left_score = dom_score(a);
    int64_t right_score = dom_score(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(Registry *reg, const char *role, int64_t min_power,
                int64_t max_cost, CharacterClass *out, int capacity) {
    CharacterClass all[MAX_ENTITIES];
    int total = reg_all(reg, all, MAX_ENTITIES);
    int count = 0;
    for (int i = 0; i < total; i++) {
        if (strcmp(role, "ALL") != 0 && strcmp(all[i].role, role) != 0) {
            continue;
        }
        if (all[i].power < min_power || all[i].cost > max_cost) {
            continue;
        }
        if (count < capacity) {
            out[count] = all[i];
            count++;
        }
    }
    return count;
}

int srch_leaderboard(Registry *reg, int64_t limit, CharacterClass *out, int capacity) {
    CharacterClass all[MAX_ENTITIES];
    int total = reg_all(reg, all, MAX_ENTITIES);
    qsort(all, (size_t)total, sizeof(CharacterClass), compare_ranked);
    int count = total;
    if ((int64_t)count > limit) {
        count = (int)limit;
    }
    if (count > capacity) {
        count = capacity;
    }
    for (int i = 0; i < count; i++) {
        out[i] = all[i];
    }
    return count;
}

int srch_candidate_pool(Registry *reg, const char *role,
                        CharacterClass *out, int capacity) {
    CharacterClass all[MAX_ENTITIES];
    CharacterClass matched[MAX_ENTITIES];
    int total = reg_all(reg, all, MAX_ENTITIES);
    int count = 0;
    for (int i = 0; i < total; i++) {
        if (strcmp(all[i].role, role) == 0) {
            matched[count] = all[i];
            count++;
        }
    }
    qsort(matched, (size_t)count, sizeof(CharacterClass), compare_candidates);
    if (count > 4) {
        count = 4;
    }
    if (count > capacity) {
        count = capacity;
    }
    for (int i = 0; i < count; i++) {
        out[i] = matched[i];
    }
    return count;
}

static bool ids_before(const CharacterClass *left, int left_count,
                       const CharacterClass *right, int right_count) {
    int common = left_count < right_count ? left_count : right_count;
    for (int i = 0; i < common; i++) {
        int comparison = strcmp(left[i].id, right[i].id);
        if (comparison != 0) {
            return comparison < 0;
        }
    }
    return left_count < right_count;
}

static bool is_better(const Recommendation *candidate, const Recommendation *incumbent) {
    if (candidate->value != incumbent->value) {
        return candidate->value > incumbent->value;
    }
    if (candidate->cost != incumbent->cost) {
        return candidate->cost < incumbent->cost;
    }
    return ids_before(candidate->members, candidate->member_count,
                      incumbent->members, incumbent->member_count);
}

Recommendation srch_recommend(Registry *reg, int64_t budget) {
    CharacterClass pools[4][4];
    int sizes[4];
    const CharacterClass *options[4][5];
    int option_counts[4];
    for (int i = 0; i < 4; i++) {
        sizes[i] = srch_candidate_pool(reg, dom_roles[i], pools[i], 4);
        if (sizes[i] == 0) {
            options[i][0] = NULL;
            option_counts[i] = 1;
        } else {
            for (int j = 0; j < sizes[i]; j++) {
                options[i][j] = &pools[i][j];
            }
            option_counts[i] = sizes[i];
        }
    }
    Recommendation best;
    memset(&best, 0, sizeof(best));
    for (int ti = 0; ti < option_counts[0]; ti++) {
        for (int hi = 0; hi < option_counts[1]; hi++) {
            for (int di = 0; di < option_counts[2]; di++) {
                for (int si = 0; si < option_counts[3]; si++) {
                    const CharacterClass *chosen[4] = {
                        options[0][ti], options[1][hi],
                        options[2][di], options[3][si]
                    };
                    Recommendation candidate;
                    memset(&candidate, 0, sizeof(candidate));
                    for (int i = 0; i < 4; i++) {
                        if (chosen[i] != NULL) {
                            candidate.members[candidate.member_count] = *chosen[i];
                            candidate.member_count++;
                        }
                    }
                    if (candidate.member_count == 0) {
                        continue;
                    }
                    candidate.value = 50 * candidate.member_count;
                    if (candidate.member_count == 4) {
                        candidate.value += 300;
                    }
                    for (int i = 0; i < candidate.member_count; i++) {
                        candidate.cost += candidate.members[i].cost;
                        candidate.value += dom_score(&candidate.members[i]);
                    }
                    if (candidate.cost > budget) {
                        continue;
                    }
                    candidate.found = true;
                    if (!best.found || is_better(&candidate, &best)) {
                        best = candidate;
                    }
                }
            }
        }
    }
    return best;
}
