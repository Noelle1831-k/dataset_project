#include "app.h"

static int goal_weight(const char *goal, const char *category) {
    if (strcmp(goal, "strength") == 0) {
        if (strcmp(category, "strength") == 0) { return 3; }
        if (strcmp(category, "cardio") == 0) { return 1; }
        if (strcmp(category, "mobility") == 0) { return 1; }
    } else if (strcmp(goal, "cardio") == 0) {
        if (strcmp(category, "strength") == 0) { return 1; }
        if (strcmp(category, "cardio") == 0) { return 3; }
        if (strcmp(category, "mobility") == 0) { return 1; }
    } else if (strcmp(goal, "mobility") == 0) {
        if (strcmp(category, "strength") == 0) { return 1; }
        if (strcmp(category, "cardio") == 0) { return 1; }
        if (strcmp(category, "mobility") == 0) { return 3; }
    } else if (strcmp(goal, "loss") == 0) {
        if (strcmp(category, "strength") == 0) { return 2; }
        if (strcmp(category, "cardio") == 0) { return 3; }
        if (strcmp(category, "mobility") == 0) { return 1; }
    }
    return 1;
}

int ranking_score(const Profile *profile, const Exercise *exercise) {
    int weight = goal_weight(profile->goal, exercise->category);
    int gap = exercise->intensity - profile->level;
    if (gap < 0) {
        gap = -gap;
    }
    int closeness = 10 - gap;
    int duration_bonus = 40 - exercise->duration;
    if (duration_bonus < 0) {
        duration_bonus = 0;
    }
    return weight * 100 + closeness * 6 + duration_bonus;
}

void ranking_plan(Store *store, const Profile *profile, Plan *plan) {
    memset(plan, 0, sizeof(*plan));
    strcpy(plan->uid, profile->uid);
    Exercise candidates[MAX_EXERCISES];
    int count = store->exercise_count;
    int index = 0;
    while (index < count) {
        candidates[index] = store->exercises[index];
        index += 1;
    }
    index = 1;
    while (index < count) {
        Exercise key = candidates[index];
        int key_score = ranking_score(profile, &key);
        int position = index - 1;
        while (position >= 0) {
            int other_score = ranking_score(profile, &candidates[position]);
            if (other_score > key_score) {
                break;
            }
            if (other_score == key_score && strcmp(candidates[position].eid, key.eid) < 0) {
                break;
            }
            candidates[position + 1] = candidates[position];
            position -= 1;
        }
        candidates[position + 1] = key;
        index += 1;
    }
    index = 0;
    while (index < count && plan->count < MAX_PLAN_ITEMS) {
        Exercise *exercise = &candidates[index];
        if (plan->total + exercise->duration <= profile->minutes) {
            strcpy(plan->items[plan->count].eid, exercise->eid);
            plan->items[plan->count].duration = exercise->duration;
            plan->count += 1;
            plan->total += exercise->duration;
        }
        index += 1;
    }
    int blocks = (plan->total + 29) / 30;
    if (blocks > 7) {
        blocks = 7;
    }
    plan->rest_days = 7 - blocks;
}
