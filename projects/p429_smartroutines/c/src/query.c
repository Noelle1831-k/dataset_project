#include "app.h"

void print_exercise_list(const App *app, bool has_category, const char *category) {
    Exercise chosen[MAX_EXERCISES];
    int count = 0;
    int index = 0;
    while (index < app->exercise_count) {
        if (!has_category || strcmp(app->exercises[index].category, category) == 0) {
            chosen[count] = app->exercises[index];
            count += 1;
        }
        index += 1;
    }
    int outer = 1;
    while (outer < count) {
        Exercise key = chosen[outer];
        int inner = outer;
        while (inner > 0 && strcmp(key.id, chosen[inner - 1].id) < 0) {
            chosen[inner] = chosen[inner - 1];
            inner -= 1;
        }
        chosen[inner] = key;
        outer += 1;
    }
    printf("EXLIST %d\n", count);
    index = 0;
    while (index < count) {
        const Exercise *item = &chosen[index];
        printf("EX %s %s %s %d %d %s %d %d\n", item->id, item->name, item->category,
               item->minutes, item->intensity, item->equipment, item->calories,
               item->popularity);
        index += 1;
    }
}

void print_profile(const User *user) {
    printf("USER %s %d %s %d %s %d %d %d\n", user->id, user->level, user->goal,
           user->max_minutes, user->equipment, user->sessions, user->total_minutes,
           user->total_calories);
}

void print_plan(const Plan *plan) {
    printf("PLAN %s %s %d %d %d\n", plan->id, plan->user_id, plan->item_count,
           plan->minutes, plan->calories);
    int index = 0;
    while (index < plan->item_count) {
        const PlanItem *item = &plan->items[index];
        printf("ITEM %s %d %d\n", item->id, item->minutes, item->intensity);
        index += 1;
    }
}
