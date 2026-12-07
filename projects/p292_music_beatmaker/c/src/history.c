#include "app.h"

void push_undo(App *app, int kind, const char *id, const Hit *old) {
    if (app->history_count >= MAX_HISTORY) {
        for (int index = 0; index + 1 < app->history_count; index += 1) {
            app->history[index] = app->history[index + 1];
        }
        app->history_count -= 1;
    }
    UndoRec *record = &app->history[app->history_count];
    record->kind = kind;
    copy_text(record->id, MAX_ID, id);
    record->has_old = old != NULL;
    if (old != NULL) {
        record->old = *old;
    }
    app->history_count += 1;
}

int undo_last(App *app, UndoRec *record) {
    if (app->history_count == 0) {
        return 0;
    }
    app->history_count -= 1;
    *record = app->history[app->history_count];
    if (record->kind == KIND_ADD) {
        drop_hit(app, record->id);
    } else if (record->kind == KIND_SET && record->has_old) {
        Hit *hit = find_hit(app, record->id);
        if (hit != NULL) {
            *hit = record->old;
        } else {
            put_hit(app, &record->old);
        }
    } else if (record->kind == KIND_DEL && record->has_old) {
        if (find_hit(app, record->id) == NULL) {
            put_hit(app, &record->old);
        }
    }
    return 1;
}

int history_depth(const App *app) {
    return app->history_count;
}
