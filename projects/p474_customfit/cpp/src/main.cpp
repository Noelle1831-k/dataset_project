#include "app.hpp"

#include <iostream>

using namespace std;

static void run_profile(Store &store, const vector<string> &args) {
    Profile spec;
    string error;
    if (!parser::parse_profile(args, spec, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    if (!mutations::save_profile(store, spec, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    cout << "OK PROFILE " << spec.uid << '\n';
}

static void run_add(Store &store, const vector<string> &args) {
    Exercise spec;
    string error;
    if (!parser::parse_add(args, spec, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    if (!mutations::add_exercise(store, spec, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    cout << "OK ADD " << spec.eid << '\n';
}

static void run_plan(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        cout << "ERR ARG_COUNT\n";
        return;
    }
    if (!parser::valid_id(args[0])) {
        cout << "ERR INVALID_ID\n";
        return;
    }
    Profile *profile = nullptr;
    string error;
    if (!storelib::require_profile(store, args[0], profile, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    Plan plan = ranking::plan_for_profile(store, args[0], *profile);
    cout << "PLAN " << args[0] << " " << plan.items.size() << " " << plan.total << " " << plan.rest_days << '\n';
    for (const PlanItem &item : plan.items) {
        cout << "ITEM " << item.eid << " " << item.duration << '\n';
    }
    cout << "END\n";
}

static void run_log(Store &store, const vector<string> &args) {
    Log spec;
    string error;
    if (!parser::parse_log(args, spec, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    Log saved;
    if (!mutations::log_session(store, spec, saved, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    cout << "OK LOG " << saved.uid << " " << saved.eid << " " << saved.day << '\n';
}

static void run_undo(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        cout << "ERR ARG_COUNT\n";
        return;
    }
    string kind;
    string error;
    if (!history::undo_last(store, kind, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    cout << "OK UNDO " << kind << '\n';
}

static void run_list(Store &store, const vector<string> &args) {
    ListQuery spec;
    string error;
    if (!parser::parse_list(args, spec, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    Profile *profile = nullptr;
    if (!storelib::require_profile(store, spec.uid, profile, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    int total = 0;
    vector<Log> items = query::list_sessions(store, profile->uid, spec.category, total);
    cout << "LIST " << spec.uid << " " << items.size() << " " << total << '\n';
    for (const Log &item : items) {
        cout << "ITEM " << item.day << " " << item.eid << " " << item.minutes << '\n';
    }
    cout << "END\n";
}

static void run_stats(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        cout << "ERR ARG_COUNT\n";
        return;
    }
    if (!parser::valid_id(args[0])) {
        cout << "ERR INVALID_ID\n";
        return;
    }
    Profile *profile = nullptr;
    string error;
    if (!storelib::require_profile(store, args[0], profile, error)) {
        cout << "ERR " << error << '\n';
        return;
    }
    Stats stats = analytics::compute_stats(store, profile->uid);
    cout << "STATS " << stats.uid << " " << stats.sessions << " " << stats.total << " ";
    cout << stats.average << " " << stats.streak << " " << stats.active_days << '\n';
    cout << "CAT " << stats.cat_strength << " " << stats.cat_cardio << " " << stats.cat_mobility << '\n';
    cout << "FAV " << stats.favorite_eid << " " << stats.favorite_minutes << '\n';
    cout << "END\n";
}

static void dispatch(Store &store, const string &command, const vector<string> &args) {
    if (command == "PROFILE") {
        run_profile(store, args);
    } else if (command == "ADD") {
        run_add(store, args);
    } else if (command == "PLAN") {
        run_plan(store, args);
    } else if (command == "LOG") {
        run_log(store, args);
    } else if (command == "UNDO") {
        run_undo(store, args);
    } else if (command == "LIST") {
        run_list(store, args);
    } else if (command == "STATS") {
        run_stats(store, args);
    } else {
        cout << "ERR UNKNOWN_COMMAND\n";
    }
}

int main() {
    Store store;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "QUIT") {
            if (args.empty()) {
                break;
            }
            cout << "ERR ARG_COUNT\n";
            continue;
        }
        dispatch(store, command, args);
    }
    return 0;
}
