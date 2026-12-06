#include "app.hpp"

using namespace std;

string cmd_add_profile(State &state, History &history,
                       const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    const string &id = args[0];
    const string &role = args[1];
    const string &field = args[2];
    if (!is_ident(id)) {
        return "ERR ID";
    }
    if (!is_role(role)) {
        return "ERR ROLE";
    }
    if (!is_field(field)) {
        return "ERR FIELD";
    }
    int score = 0;
    if (!in_range(args[3], 0, 100, score)) {
        return "ERR SCORE";
    }
    int cap = 0;
    if (!in_range(args[4], 0, 10, cap)) {
        return "ERR CAP";
    }
    if (role != "pro" && cap != 0) {
        return "ERR CAP";
    }
    if (get_profile(state, id) != NULL) {
        return "ERR EXISTS";
    }
    add_profile(state, id, role, field, score, cap);
    record_add_profile(history, id);
    return "OK PROFILE " + id;
}

string cmd_update_profile(State &state, History &history,
                          const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    const string &id = args[0];
    const string &field = args[1];
    if (!is_ident(id)) {
        return "ERR ID";
    }
    if (!is_field(field)) {
        return "ERR FIELD";
    }
    int score = 0;
    if (!in_range(args[2], 0, 100, score)) {
        return "ERR SCORE";
    }
    int cap = 0;
    if (!in_range(args[3], 0, 10, cap)) {
        return "ERR CAP";
    }
    Profile *profile = get_profile(state, id);
    if (profile == NULL) {
        return "ERR NOUSER";
    }
    if (profile->role != "pro" && cap != 0) {
        return "ERR CAP";
    }
    int accepted = accepted_for_pro(state, id);
    if (profile->role == "pro" && cap < accepted) {
        return "ERR CAPACITY";
    }
    record_update_profile(history, id, profile->field, profile->score,
                          profile->cap);
    profile->field = field;
    profile->score = score;
    profile->cap = cap;
    return "OK PROFILE " + id;
}

string cmd_delete_profile(State &state, History &history,
                          const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    const string &id = args[0];
    if (!is_ident(id)) {
        return "ERR ID";
    }
    Profile *profile = get_profile(state, id);
    if (profile == NULL) {
        return "ERR NOUSER";
    }
    if (has_reference(state, id)) {
        return "ERR BUSY";
    }
    record_delete_profile(history, *profile);
    remove_profile(state, id);
    return "OK PROFILE " + id;
}

string cmd_new_request(State &state, History &history,
                       const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const string &student = args[0];
    const string &pro = args[1];
    if (!is_ident(student) || !is_ident(pro)) {
        return "ERR ID";
    }
    Profile *student_profile = get_profile(state, student);
    Profile *pro_profile = get_profile(state, pro);
    if (student_profile == NULL || pro_profile == NULL) {
        return "ERR NOUSER";
    }
    if (student_profile->role != "student" && student_profile->role != "grad") {
        return "ERR ROLE";
    }
    if (pro_profile->role != "pro") {
        return "ERR ROLE";
    }
    if (student == pro) {
        return "ERR SELF";
    }
    if (find_pair_request(state, student, pro) != NULL) {
        return "ERR DUPREQ";
    }
    string rid = add_request(state, student, pro);
    record_new_request(history, rid);
    return "OK REQUEST " + rid;
}

string cmd_respond_request(State &state, History &history,
                           const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const string &rid = args[0];
    const string &action = args[1];
    if (!is_ident(rid)) {
        return "ERR ID";
    }
    if (action != "accept" && action != "decline") {
        return "ERR ARGS";
    }
    Request *req = get_request(state, rid);
    if (req == NULL) {
        return "ERR NOREQ";
    }
    if (req->status != "pending") {
        return "ERR REQSTATE";
    }
    if (action == "accept") {
        Profile *profile = get_profile(state, req->pro);
        if (accepted_for_pro(state, req->pro) >= profile->cap) {
            return "ERR CAPACITY";
        }
        req->status = "accepted";
        record_response(history, rid);
        return "OK REQUEST " + rid + " ACCEPTED";
    }
    req->status = "declined";
    record_response(history, rid);
    return "OK REQUEST " + rid + " DECLINED";
}

string cmd_send_message(State &state, History &history,
                        const vector<string> &args) {
    if (args.size() < 2) {
        return "ERR ARGS";
    }
    const string &sender = args[0];
    const string &receiver = args[1];
    if (!is_ident(sender) || !is_ident(receiver)) {
        return "ERR ID";
    }
    if (get_profile(state, sender) == NULL) {
        return "ERR NOUSER";
    }
    if (get_profile(state, receiver) == NULL) {
        return "ERR NOUSER";
    }
    if (sender == receiver) {
        return "ERR SELF";
    }
    if (!accepted_pair(state, sender, receiver)) {
        return "ERR NOTCONNECTED";
    }
    vector<string> words;
    for (size_t i = 2; i < args.size(); ++i) {
        words.push_back(args[i]);
    }
    bool ok = false;
    string text = normalize_text(words, ok);
    if (!ok) {
        return "ERR TEXT";
    }
    int seq = add_message(state, sender, receiver, text);
    record_message(history, seq);
    return "OK MSG m" + to_string(seq);
}
