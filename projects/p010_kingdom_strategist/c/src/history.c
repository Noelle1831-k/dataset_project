#include "app.h"

void snapshot(App *app) {
    if (app->history_len >= MAX_HISTORY) {
        memmove(&app->history[0], &app->history[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        app->history_len = MAX_HISTORY - 1;
    }
    Snapshot *entry = &app->history[app->history_len];
    entry->tick = app->tick;
    memcpy(entry->kingdoms, app->kingdoms, sizeof(app->kingdoms));
    app->history_len += 1;
}

bool undo(App *app) {
    if (app->history_len <= 0) {
        return false;
    }
    app->history_len -= 1;
    Snapshot *entry = &app->history[app->history_len];
    app->tick = entry->tick;
    memcpy(app->kingdoms, entry->kingdoms, sizeof(app->kingdoms));
    return true;
}

void clear_history(App *app) {
    app->history_len = 0;
}

int history_depth(const App *app) {
    return app->history_len;
}
