#include "app.h"

void print_global_stats(const App *app) {
    Counts counts = global_counts(app);
    printf("STATS ex=%d users=%d plans=%d completed=%d minutes=%d calories=%d\n",
           counts.exercises, counts.users, counts.plans, counts.completed,
           counts.minutes, counts.calories);
}

bool print_user_stats(const App *app, const char *uid) {
    const User *user = NULL;
    int index = 0;
    while (index < app->user_count) {
        if (strcmp(app->users[index].id, uid) == 0) {
            user = &app->users[index];
            break;
        }
        index += 1;
    }
    if (user == NULL) {
        return false;
    }
    int plans = 0;
    index = 0;
    while (index < app->plan_count) {
        if (strcmp(app->plans[index].user_id, uid) == 0) {
            plans += 1;
        }
        index += 1;
    }
    printf("STATS uid=%s sessions=%d plans=%d minutes=%d calories=%d\n", uid,
           user->sessions, plans, user->total_minutes, user->total_calories);
    return true;
}

void print_top(const Exercise *items, int count) {
    printf("TOP %d\n", count);
    int position = 1;
    int index = 0;
    while (index < count) {
        const Exercise *item = &items[index];
        printf("RANK %d %s %d %d %d\n", position, item->id, item->popularity,
               item->intensity, item->calories);
        position += 1;
        index += 1;
    }
}
