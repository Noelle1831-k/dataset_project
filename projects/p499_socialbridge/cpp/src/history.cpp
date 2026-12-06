#include "app.hpp"

using namespace std;

static Action make_action(const string &kind, const string &ident) {
    Action action;
    action.kind = kind;
    action.ident = ident;
    action.old_score = 0;
    action.old_cap = 0;
    action.seq = 0;
    return action;
}

void record_add_profile(History &history, const string &id) {
    history.records.push_back(make_action("add_profile", id));
}

void record_update_profile(History &history, const string &id,
                           const string &field, int score, int cap) {
    Action action = make_action("update_profile", id);
    action.old_field = field;
    action.old_score = score;
    action.old_cap = cap;
    history.records.push_back(action);
}

void record_delete_profile(History &history, const Profile &profile) {
    Action action = make_action("delete_profile", profile.id);
    action.old_role = profile.role;
    action.old_field = profile.field;
    action.old_score = profile.score;
    action.old_cap = profile.cap;
    history.records.push_back(action);
}

void record_new_request(History &history, const string &rid) {
    history.records.push_back(make_action("new_request", rid));
}

void record_response(History &history, const string &rid) {
    history.records.push_back(make_action("response", rid));
}

void record_message(History &history, int seq) {
    Action action = make_action("message", "");
    action.seq = seq;
    history.records.push_back(action);
}

void apply_inverse(State &state, const Action &action) {
    if (action.kind == "add_profile") {
        remove_profile(state, action.ident);
    } else if (action.kind == "update_profile") {
        Profile *profile = get_profile(state, action.ident);
        if (profile != NULL) {
            profile->field = action.old_field;
            profile->score = action.old_score;
            profile->cap = action.old_cap;
        }
    } else if (action.kind == "delete_profile") {
        add_profile(state, action.ident, action.old_role, action.old_field,
                    action.old_score, action.old_cap);
    } else if (action.kind == "new_request") {
        for (size_t i = 0; i < state.requests.size(); ++i) {
            if (state.requests[i].rid == action.ident) {
                state.requests.erase(state.requests.begin() +
                                     static_cast<long>(i));
                break;
            }
        }
    } else if (action.kind == "response") {
        Request *req = get_request(state, action.ident);
        if (req != NULL) {
            req->status = "pending";
        }
    } else if (action.kind == "message") {
        remove_message(state, action.seq);
    }
}

int undo_history(State &state, History &history, int amount) {
    int actual = 0;
    while (actual < amount && !history.records.empty()) {
        Action action = history.records.back();
        history.records.pop_back();
        apply_inverse(state, action);
        actual += 1;
    }
    return actual;
}
