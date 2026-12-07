#include "app.h"

void push_snapshot(App *app, const char *label) {
    while (app->history_count >= MAX_HISTORY) {
        for (int i = 1; i < app->history_count; i += 1) {
            app->history[i - 1] = app->history[i];
        }
        app->history_count -= 1;
    }
    HistoryEntry *entry = &app->history[app->history_count];
    clone_engine(&app->engine, &entry->state);
    strncpy(entry->label, label, MAX_ID_LEN);
    entry->label[MAX_ID_LEN] = '\0';
    app->history_count += 1;
}

void drop_snapshot(App *app) {
    if (app->history_count > 0) {
        app->history_count -= 1;
    }
}

int undo_last(App *app, char *label) {
    if (app->history_count <= 0) {
        return 0;
    }
    HistoryEntry *entry = &app->history[app->history_count - 1];
    strcpy(label, entry->label);
    restore_engine(&app->engine, &entry->state);
    app->history_count -= 1;
    return 1;
}

int history_depth(const App *app) {
    int total = 0;
    for (int i = 0; i < app->history_count; i += 1) {
        total += 1;
    }
    return total;
}
