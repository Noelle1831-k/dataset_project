#include "app.hpp"

static void history_push(History &journal, const Action &action) {
    if (journal.records.size() >= static_cast<std::size_t>(MAX_ACTIONS)) {
        journal.records.erase(journal.records.begin());
    }
    journal.records.push_back(action);
}

void history_clear(History &journal) {
    journal.records.clear();
}

void history_record_add(History &journal, int event_id) {
    Action action;
    action.kind = "ADD";
    action.event_id = event_id;
    action.team_id = 0;
    action.players = 0;
    history_push(journal, action);
}

void history_record_register(History &journal, int event_id, int team_id, int players) {
    Action action;
    action.kind = "REGISTER";
    action.event_id = event_id;
    action.team_id = team_id;
    action.players = players;
    history_push(journal, action);
}

void history_record_assign(History &journal, int event_id) {
    Action action;
    action.kind = "ASSIGN";
    action.event_id = event_id;
    action.team_id = 0;
    action.players = 0;
    history_push(journal, action);
}

void history_record_result(History &journal, int event_id) {
    Action action;
    action.kind = "RESULT";
    action.event_id = event_id;
    action.team_id = 0;
    action.players = 0;
    history_push(journal, action);
}

void history_record_remove(History &journal, const Event &snapshot) {
    Action action;
    action.kind = "REMOVE";
    action.event_id = snapshot.id;
    action.team_id = 0;
    action.players = 0;
    action.snapshot = snapshot;
    history_push(journal, action);
}

bool history_undo(History &journal, Store &state) {
    if (journal.records.empty()) {
        return false;
    }
    Action action = journal.records.back();
    journal.records.pop_back();
    if (action.kind == "ADD") {
        store_remove(state, action.event_id);
        return true;
    }
    if (action.kind == "REMOVE") {
        return store_restore(state, action.snapshot);
    }
    Event *event = store_get(state, action.event_id);
    if (event == nullptr) {
        return false;
    }
    if (action.kind == "REGISTER") {
        return store_remove_team(*event, action.team_id, action.players);
    }
    if (action.kind == "ASSIGN") {
        event->referee.clear();
        return true;
    }
    if (action.kind == "RESULT") {
        event->played = 0;
        event->home_score = 0;
        event->away_score = 0;
        return true;
    }
    return false;
}
