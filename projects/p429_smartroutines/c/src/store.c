#include "app.h"

void copy_text(char *dest, size_t size, const char *source) {
    if (size == 0) {
        return;
    }
    size_t index = 0;
    while (index + 1 < size && source[index] != '\0') {
        dest[index] = source[index];
        index += 1;
    }
    dest[index] = '\0';
}

void init_app(App *app) {
    memset(app, 0, sizeof(App));
}

Exercise *find_exercise(App *app, const char *id) {
    int index = 0;
    while (index < app->exercise_count) {
        if (strcmp(app->exercises[index].id, id) == 0) {
            return &app->exercises[index];
        }
        index += 1;
    }
    return NULL;
}

User *find_user(App *app, const char *id) {
    int index = 0;
    while (index < app->user_count) {
        if (strcmp(app->users[index].id, id) == 0) {
            return &app->users[index];
        }
        index += 1;
    }
    return NULL;
}

Plan *find_plan(App *app, const char *id) {
    int index = 0;
    while (index < app->plan_count) {
        if (strcmp(app->plans[index].id, id) == 0) {
            return &app->plans[index];
        }
        index += 1;
    }
    return NULL;
}

void remove_exercise(App *app, const char *id) {
    int index = 0;
    while (index < app->exercise_count) {
        if (strcmp(app->exercises[index].id, id) == 0) {
            int move = index;
            while (move + 1 < app->exercise_count) {
                app->exercises[move] = app->exercises[move + 1];
                move += 1;
            }
            app->exercise_count -= 1;
            return;
        }
        index += 1;
    }
}

void remove_user(App *app, const char *id) {
    int index = 0;
    while (index < app->user_count) {
        if (strcmp(app->users[index].id, id) == 0) {
            int move = index;
            while (move + 1 < app->user_count) {
                app->users[move] = app->users[move + 1];
                move += 1;
            }
            app->user_count -= 1;
            return;
        }
        index += 1;
    }
}

void remove_plan(App *app, const char *id) {
    int index = 0;
    while (index < app->plan_count) {
        if (strcmp(app->plans[index].id, id) == 0) {
            int move = index;
            while (move + 1 < app->plan_count) {
                app->plans[move] = app->plans[move + 1];
                move += 1;
            }
            app->plan_count -= 1;
            return;
        }
        index += 1;
    }
}

Counts global_counts(const App *app) {
    Counts counts;
    memset(&counts, 0, sizeof(Counts));
    counts.exercises = app->exercise_count;
    counts.users = app->user_count;
    counts.plans = app->plan_count;
    int index = 0;
    while (index < app->plan_count) {
        if (app->plans[index].completed) {
            counts.completed += 1;
        }
        index += 1;
    }
    index = 0;
    while (index < app->user_count) {
        counts.minutes += app->users[index].total_minutes;
        counts.calories += app->users[index].total_calories;
        index += 1;
    }
    return counts;
}
