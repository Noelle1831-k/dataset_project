#include "app.h"

static void action_id(char *destination, const char *source) {
    strncpy(destination, source, ID_LEN - 1);
    destination[ID_LEN - 1] = '\0';
}

static void make_room(Session *session) {
    if (session->history_count < MAX_HISTORY) {
        return;
    }
    free(session->history[0].removed);
    int index = 1;
    while (index < session->history_count) {
        session->history[index - 1] = session->history[index];
        index += 1;
    }
    session->history_count -= 1;
}

void history_record_add(Session *session, const char *car_id) {
    make_room(session);
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = ACT_ADD;
    action_id(action.id, car_id);
    session->history[session->history_count] = action;
    session->history_count += 1;
}

void history_record_tune(Session *session, const char *car_id, const Car *old_car) {
    make_room(session);
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = ACT_TUNE;
    action_id(action.id, car_id);
    action.old_car = *old_car;
    session->history[session->history_count] = action;
    session->history_count += 1;
}

void history_record_delete(Session *session, const char *car_id, const Car *car, Run *runs, int run_count) {
    make_room(session);
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = ACT_DELETE;
    action_id(action.id, car_id);
    action.old_car = *car;
    action.removed = runs;
    action.removed_count = run_count;
    session->history[session->history_count] = action;
    session->history_count += 1;
}

void history_record_run(Session *session, const char *run_id) {
    make_room(session);
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = ACT_RUN;
    action_id(action.run_id, run_id);
    session->history[session->history_count] = action;
    session->history_count += 1;
}

void history_clear(Session *session) {
    int index = 0;
    while (index < session->history_count) {
        free(session->history[index].removed);
        session->history[index].removed = NULL;
        index += 1;
    }
    session->history_count = 0;
}

int history_undo(Session *session, int steps) {
    int count = steps;
    if (count > session->history_count) {
        count = session->history_count;
    }
    int done = 0;
    while (done < count) {
        session->history_count -= 1;
        Action action = session->history[session->history_count];
        if (action.kind == ACT_ADD) {
            Car car;
            Run *discarded = NULL;
            int run_count = 0;
            store_remove_car(session, action.id, &car, &discarded, &run_count);
            free(discarded);
        } else if (action.kind == ACT_TUNE) {
            store_put_car(session, &action.old_car);
        } else if (action.kind == ACT_DELETE) {
            store_restore_car(session, &action.old_car, action.removed, action.removed_count);
            free(action.removed);
        } else if (action.kind == ACT_RUN) {
            store_remove_run(session, action.run_id);
        }
        done += 1;
    }
    return count;
}
