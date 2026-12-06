#include "app.hpp"

using namespace std;

void init_state(State &state) {
    state.profiles.clear();
    state.requests.clear();
    state.messages.clear();
    state.next_request = 1;
    state.next_message = 1;
}

void add_profile(State &state, const string &id, const string &role,
                 const string &field, int score, int cap) {
    Profile profile;
    profile.id = id;
    profile.role = role;
    profile.field = field;
    profile.score = score;
    profile.cap = cap;
    state.profiles.push_back(profile);
}

Profile *get_profile(State &state, const string &id) {
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        if (state.profiles[i].id == id) {
            return &state.profiles[i];
        }
    }
    return NULL;
}

const Profile *get_profile(const State &state, const string &id) {
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        if (state.profiles[i].id == id) {
            return &state.profiles[i];
        }
    }
    return NULL;
}

bool remove_profile(State &state, const string &id) {
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        if (state.profiles[i].id == id) {
            state.profiles.erase(state.profiles.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

string add_request(State &state, const string &student, const string &pro) {
    Request req;
    req.rid = "r" + to_string(state.next_request);
    state.next_request += 1;
    req.student = student;
    req.pro = pro;
    req.status = "pending";
    state.requests.push_back(req);
    return req.rid;
}

Request *get_request(State &state, const string &rid) {
    for (size_t i = 0; i < state.requests.size(); ++i) {
        if (state.requests[i].rid == rid) {
            return &state.requests[i];
        }
    }
    return NULL;
}

Request *find_pair_request(State &state, const string &left,
                           const string &right) {
    for (size_t i = 0; i < state.requests.size(); ++i) {
        Request &req = state.requests[i];
        if (req.student == left && req.pro == right) {
            return &req;
        }
        if (req.student == right && req.pro == left) {
            return &req;
        }
    }
    return NULL;
}

int accepted_for(State &state, const string &id) {
    int count = 0;
    for (size_t i = 0; i < state.requests.size(); ++i) {
        Request &req = state.requests[i];
        if (req.status == "accepted" &&
            (req.student == id || req.pro == id)) {
            count += 1;
        }
    }
    return count;
}

int accepted_for_pro(State &state, const string &pro_id) {
    int count = 0;
    for (size_t i = 0; i < state.requests.size(); ++i) {
        if (state.requests[i].status == "accepted" &&
            state.requests[i].pro == pro_id) {
            count += 1;
        }
    }
    return count;
}

bool has_reference(State &state, const string &id) {
    for (size_t i = 0; i < state.requests.size(); ++i) {
        if (state.requests[i].student == id || state.requests[i].pro == id) {
            return true;
        }
    }
    for (size_t i = 0; i < state.messages.size(); ++i) {
        if (state.messages[i].sender == id || state.messages[i].receiver == id) {
            return true;
        }
    }
    return false;
}

int add_message(State &state, const string &sender, const string &receiver,
                const string &text) {
    int seq = state.next_message;
    state.next_message += 1;
    Message msg;
    msg.seq = seq;
    msg.sender = sender;
    msg.receiver = receiver;
    msg.text = text;
    state.messages.push_back(msg);
    return seq;
}

bool remove_message(State &state, int seq) {
    for (size_t i = 0; i < state.messages.size(); ++i) {
        if (state.messages[i].seq == seq) {
            state.messages.erase(state.messages.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

bool accepted_pair(State &state, const string &left, const string &right) {
    for (size_t i = 0; i < state.requests.size(); ++i) {
        Request &req = state.requests[i];
        if (req.status != "accepted") {
            continue;
        }
        if (req.student == left && req.pro == right) {
            return true;
        }
        if (req.student == right && req.pro == left) {
            return true;
        }
    }
    return false;
}
