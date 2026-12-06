#include "app.h"

int candidate_score(const Exercise *item, const User *user) {
    int score = goal_bonus(user->goal, item->category);
    int difference = item->intensity > user->level ?
                     item->intensity - user->level : user->level - item->intensity;
    score += 50 - 10 * difference;
    if (strcmp(item->equipment, user->equipment) == 0) {
        score += 20;
    }
    return score;
}

static bool route_better(const Exercise *left, const Exercise *right, const User *user) {
    int left_score = candidate_score(left, user);
    int right_score = candidate_score(right, user);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->intensity != right->intensity) {
        return left->intensity > right->intensity;
    }
    return strcmp(left->id, right->id) < 0;
}

int build_route(const App *app, const User *user, PlanItem *items) {
    Exercise candidates[MAX_EXERCISES];
    int count = 0;
    int limit = equipment_tier(user->equipment);
    int index = 0;
    while (index < app->exercise_count) {
        const Exercise *item = &app->exercises[index];
        if (equipment_tier(item->equipment) <= limit) {
            candidates[count] = *item;
            count += 1;
        }
        index += 1;
    }
    int outer = 1;
    while (outer < count) {
        Exercise key = candidates[outer];
        int inner = outer;
        while (inner > 0 && route_better(&key, &candidates[inner - 1], user)) {
            candidates[inner] = candidates[inner - 1];
            inner -= 1;
        }
        candidates[inner] = key;
        outer += 1;
    }
    int remaining = user->max_minutes;
    int chosen = 0;
    index = 0;
    while (index < count) {
        if (chosen >= MAX_ITEMS) {
            break;
        }
        if (candidates[index].minutes > remaining) {
            index += 1;
            continue;
        }
        memset(&items[chosen], 0, sizeof(PlanItem));
        copy_text(items[chosen].id, MAX_ID + 1, candidates[index].id);
        items[chosen].minutes = candidates[index].minutes;
        items[chosen].intensity = candidates[index].intensity;
        remaining -= candidates[index].minutes;
        chosen += 1;
        index += 1;
    }
    return chosen;
}

static bool top_better(const Exercise *left, const Exercise *right) {
    if (left->popularity != right->popularity) {
        return left->popularity > right->popularity;
    }
    if (left->intensity != right->intensity) {
        return left->intensity > right->intensity;
    }
    return strcmp(left->id, right->id) < 0;
}

int ranked_exercises(const App *app, int count, bool has_category, const char *category,
                     Exercise *out) {
    int found = 0;
    int index = 0;
    while (index < app->exercise_count) {
        const Exercise *item = &app->exercises[index];
        if (!has_category || strcmp(item->category, category) == 0) {
            out[found] = *item;
            found += 1;
        }
        index += 1;
    }
    int outer = 1;
    while (outer < found) {
        Exercise key = out[outer];
        int inner = outer;
        while (inner > 0 && top_better(&key, &out[inner - 1])) {
            out[inner] = out[inner - 1];
            inner -= 1;
        }
        out[inner] = key;
        outer += 1;
    }
    if (found > count) {
        found = count;
    }
    return found;
}
