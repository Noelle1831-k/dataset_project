#include "common.h"

typedef struct {
    Exercise exercise;
    int64_t score;
} Candidate;

static MetricKind sort_metric;

int64_t srch_exercise_score(const Profile *profile, const Exercise *exercise) {
    int64_t weight = dom_muscle_weight(profile->goal, exercise->muscle);
    int gap = profile->level - exercise->level;
    if (gap < 0) {
        gap = -gap;
    }
    int64_t score = 100 + weight + exercise->intensity * 15 + (5 - gap) * 10;
    if (strcmp(exercise->equipment, "none") == 0) {
        score += 5;
    } else if (strcmp(exercise->equipment, profile->equipment) == 0) {
        score += 15;
    }
    return score;
}

static int candidate_compare(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->exercise.intensity != b->exercise.intensity) {
        return a->exercise.intensity > b->exercise.intensity ? -1 : 1;
    }
    if (a->exercise.minutes != b->exercise.minutes) {
        return a->exercise.minutes < b->exercise.minutes ? -1 : 1;
    }
    return strcmp(a->exercise.ex, b->exercise.ex);
}

PlanResult srch_build_plan(const Registry *registry, const Profile *profile) {
    Candidate ranked[MAX_EXERCISES];
    int count = 0;
    for (int index = 0; index < registry->exercise_count; ++index) {
        const Exercise *exercise = &registry->exercises[index];
        if (dom_is_compatible(profile, exercise)) {
            ranked[count].exercise = *exercise;
            ranked[count].score = srch_exercise_score(profile, exercise);
            count += 1;
        }
    }
    qsort(ranked, (size_t)count, sizeof(Candidate), candidate_compare);
    PlanResult result;
    memset(&result, 0, sizeof(result));
    int muscle_counts[5] = {0, 0, 0, 0, 0};
    int remaining = profile->minutes;
    for (int index = 0; index < count && result.count < MAX_PLAN_ITEMS; ++index) {
        Candidate *candidate = &ranked[index];
        int muscle = dom_muscle_index(candidate->exercise.muscle);
        if (candidate->exercise.minutes > remaining || muscle_counts[muscle] >= 2) {
            continue;
        }
        PlanItem *item = &result.items[result.count];
        item->slot = result.count + 1;
        item->exercise = candidate->exercise;
        item->score = candidate->score;
        result.count += 1;
        result.total_minutes += candidate->exercise.minutes;
        result.total_score += candidate->score;
        remaining -= candidate->exercise.minutes;
        muscle_counts[muscle] += 1;
    }
    return result;
}

int64_t srch_metric_value(const Profile *profile, MetricKind metric) {
    if (metric == METRIC_POINTS) {
        return profile->points;
    }
    if (metric == METRIC_MINUTES) {
        return profile->total_minutes;
    }
    return profile->sessions;
}

static int rank_compare(const void *left, const void *right) {
    const Profile *a = (const Profile *)left;
    const Profile *b = (const Profile *)right;
    int64_t a_value = srch_metric_value(a, sort_metric);
    int64_t b_value = srch_metric_value(b, sort_metric);
    if (a_value != b_value) {
        return a_value > b_value ? -1 : 1;
    }
    return strcmp(a->user, b->user);
}

int srch_leaderboard(const Registry *registry, MetricKind metric, int limit, RankRow *rows) {
    Profile profiles[MAX_PROFILES];
    int count = reg_collect_profiles(registry, profiles, MAX_PROFILES);
    sort_metric = metric;
    qsort(profiles, (size_t)count, sizeof(Profile), rank_compare);
    int shown = limit < count ? limit : count;
    for (int index = 0; index < shown; ++index) {
        rows[index].position = index + 1;
        rows[index].profile = profiles[index];
        rows[index].value = srch_metric_value(&profiles[index], metric);
    }
    return shown;
}
