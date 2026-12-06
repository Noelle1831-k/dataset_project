#include "app.h"

static void evict_oldest(App *app) {
    if (app->history.count < MAX_HISTORY) {
        return;
    }
    for (int index = 1; index < MAX_HISTORY; index += 1) {
        app->history.snapshots[index - 1] = app->history.snapshots[index];
    }
    app->history.count = MAX_HISTORY - 1;
}

void push_history(App *app) {
    evict_oldest(app);
    app->history.snapshots[app->history.count] = app->state;
    app->history.count += 1;
}

int undo_last(App *app) {
    if (app->history.count == 0) {
        return 0;
    }
    app->history.count -= 1;
    app->state = app->history.snapshots[app->history.count];
    return 1;
}
