#include "app.hpp"

using namespace std;

static bool matches(const Profile &profile, const string &role,
                    const string &field, int minimum) {
    if (role != "*" && profile.role != role) {
        return false;
    }
    if (field != "*" && profile.field != field) {
        return false;
    }
    if (profile.score < minimum) {
        return false;
    }
    return true;
}

string search_profiles(State &state, const string &role,
                       const string &field, int minimum) {
    vector<const Profile *> rows;
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        if (matches(state.profiles[i], role, field, minimum)) {
            rows.push_back(&state.profiles[i]);
        }
    }
    sort(rows.begin(), rows.end(), [](const Profile *left, const Profile *right) {
        if (left->score != right->score) {
            return left->score > right->score;
        }
        return compare_ident(left->id, right->id) < 0;
    });
    string output = "RESULTS " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        const Profile *profile = rows[i];
        int accepted = accepted_for(state, profile->id);
        output += "\n" + profile->id + " " + profile->role + " " +
            profile->field + " " + to_string(profile->score) + " " +
            to_string(profile->cap) + " " + to_string(accepted);
    }
    return output;
}

string run_search(State &state, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    const string &role = args[0];
    const string &field = args[1];
    if (role != "*" && !is_role(role)) {
        return "ERR ROLE";
    }
    if (field != "*" && !is_field(field)) {
        return "ERR FIELD";
    }
    int minimum = 0;
    if (!in_range(args[2], 0, 100, minimum)) {
        return "ERR SCORE";
    }
    return search_profiles(state, role, field, minimum);
}

string inbox_for(State &state, const string &id) {
    vector<const Message *> rows;
    for (size_t i = 0; i < state.messages.size(); ++i) {
        if (state.messages[i].receiver == id) {
            rows.push_back(&state.messages[i]);
        }
    }
    sort(rows.begin(), rows.end(), [](const Message *left, const Message *right) {
        return left->seq < right->seq;
    });
    string output = "INBOX " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        output += "\nm" + to_string(rows[i]->seq) + " " +
            rows[i]->sender + " " + rows[i]->text;
    }
    return output;
}

string run_inbox(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    const string &id = args[0];
    if (!is_ident(id)) {
        return "ERR ID";
    }
    if (get_profile(state, id) == NULL) {
        return "ERR NOUSER";
    }
    return inbox_for(state, id);
}
