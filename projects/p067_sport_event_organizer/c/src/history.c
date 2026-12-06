#include "app.h"

static void history_push(History *journal, const Action *action) {
    if (journal->count >= MAX_ACTIONS) {
        for (int index = 1; index < journal->count; index++) {
            journal->records[index - 1] = journal->records[index];
        }
        journal->count--;
    }
    journal->records[journal->count] = *action;
    journal->count++;
}

static void action_init(Action *action, int kind, int event_id) {
    memset(action, 0, sizeof(Action));
    action->kind = kind;
    action->event_id = event_id;
}

void history_clear(History *journal) {
    journal->count = 0;
}

void history_record_add(History *journal, int event_id) {
    Action action;
    action_init(&action, ACTION_ADD, event_id);
    history_push(journal, &action);
}

void history_record_register(History *journal, int event_id, int team_id, int players) {
    Action action;
    action_init(&action, ACTION_REGISTER, event_id);
    action.team_id = team_id;
    action.players = players;
    history_push(journal, &action);
}

void history_record_assign(History *journal, int event_id) {
    Action action;
    action_init(&action, ACTION_ASSIGN, event_id);
    history_push(journal, &action);
}

void history_record_result(History *journal, int event_id) {
    Action action;
    action_init(&action, ACTION_RESULT, event_id);
    history_push(journal, &action);
}

void history_record_remove(History *journal, const Event *snapshot) {
    Action action;
    action_init(&action, ACTION_REMOVE, snapshot->id);
    action.snapshot = *snapshot;
    history_push(journal, &action);
}

int history_undo(History *journal, Store *state) {
    if (journal->count == 0) {
        return 0;
    }
    journal->count--;
    Action action = journal->records[journal->count];
    if (action.kind == ACTION_ADD) {
        store_remove(state, action.event_id);
        return 1;
    }
    if (action.kind == ACTION_REMOVE) {
        return store_restore(state, &action.snapshot);
    }
    Event *event = store_get(state, action.event_id);
    if (event == NULL) {
        return 0;
    }
    if (action.kind == ACTION_REGISTER) {
        return store_remove_team(event, action.team_id, action.players);
    }
    if (action.kind == ACTION_ASSIGN) {
        event->referee[0] = '\0';
        return 1;
    }
    if (action.kind == ACTION_RESULT) {
        event->played = 0;
        event->home_score = 0;
        event->away_score = 0;
        return 1;
    }
    return 0;
}
