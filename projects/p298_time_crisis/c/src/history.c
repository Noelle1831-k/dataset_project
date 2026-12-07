#include "app.h"

void push_history(App *app, const char *label) {
    if (app->history_count >= MAX_HISTORY) {
        memmove(&app->history[0], &app->history[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        app->history_count = MAX_HISTORY - 1;
    }
    Snapshot *snap = &app->history[app->history_count];
    copy_state(app, snap);
    snprintf(snap->label, MAX_LABEL, "%s", label);
    app->history_count += 1;
}

void cmd_undo(App *app, Tokens *args, char *out) {
    if (args->count != 0) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    if (app->history_count == 0) {
        strcpy(out, "ERR NO_HISTORY");
        return;
    }
    app->history_count -= 1;
    Snapshot *snap = &app->history[app->history_count];
    restore_state(app, snap);
    snprintf(out, OUT_MAX, "OK UNDO cmd=%s", snap->label);
}
