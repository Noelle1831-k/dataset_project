#include "app.h"

void hist_record(App *app, int id, const Entry *prior) {
    HistRec rec;
    rec.id = id;
    rec.existed = (prior != NULL) ? 1 : 0;
    if (prior != NULL) {
        rec.prior = *prior;
    } else {
        rec.prior.id = id;
        rec.prior.day = 0;
        rec.prior.symptom[0] = '\0';
        rec.prior.severity = 0;
        rec.prior.duration = 0;
    }
    if (app->hcount >= MAX_HISTORY) {
        int i = 0;
        while (i + 1 < app->hcount) {
            app->history[i] = app->history[i + 1];
            i += 1;
        }
        app->hcount -= 1;
    }
    app->history[app->hcount] = rec;
    app->hcount += 1;
}

int hist_restore(App *app, const HistRec *rec) {
    Entry *current;
    if (!rec->existed) {
        int index = store_find(app, rec->id);
        if (index < 0) {
            return 0;
        }
        store_remove_at(app, index);
        return 1;
    }
    current = store_by_id(app, rec->id);
    if (current != NULL) {
        current->day = rec->prior.day;
        snprintf(current->symptom, SYMPTOM_MAX, "%s", rec->prior.symptom);
        current->severity = rec->prior.severity;
        current->duration = rec->prior.duration;
        return 1;
    }
    return store_append(app, &rec->prior);
}

void handle_undo(App *app) {
    HistRec top;
    if (app->hcount == 0) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    top = app->history[app->hcount - 1];
    if (!hist_restore(app, &top)) {
        printf("ERR CAPACITY\n");
        return;
    }
    app->hcount -= 1;
    printf("OK %d\n", app->hcount);
}
