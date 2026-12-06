#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

State init_state() {
    State state;
    return state;
}

State snapshot_state(const State &state) {
    return state;
}

Event *find_event(State &state, const std::string &eid) {
    std::map<std::string, Event>::iterator it = state.events.find(eid);
    if (it == state.events.end()) {
        return 0;
    }
    return &it->second;
}

Player *find_player(State &state, const std::string &pid) {
    std::map<std::string, Player>::iterator it = state.players.find(pid);
    if (it == state.players.end()) {
        return 0;
    }
    return &it->second;
}

Game *find_game(State &state, const std::string &gid) {
    std::map<std::string, Game>::iterator it = state.games.find(gid);
    if (it == state.games.end()) {
        return 0;
    }
    return &it->second;
}

Session *find_session(State &state, const std::string &eid) {
    std::map<std::string, Session>::iterator it = state.sessions.find(eid);
    if (it == state.sessions.end()) {
        return 0;
    }
    return &it->second;
}

Attendee *find_attendee(State &state, const std::string &eid, const std::string &pid) {
    for (std::size_t i = 0; i < state.attendees.size(); ++i) {
        if (state.attendees[i].eid == eid && state.attendees[i].pid == pid) {
            return &state.attendees[i];
        }
    }
    return 0;
}

void add_attendee(State &state, const std::string &eid, const std::string &pid, int pref) {
    Attendee row;
    row.eid = eid;
    row.pid = pid;
    row.pref = pref;
    state.attendees.push_back(row);
}

bool remove_attendee(State &state, const std::string &eid, const std::string &pid) {
    std::vector<Attendee> kept;
    bool found = false;
    for (std::size_t i = 0; i < state.attendees.size(); ++i) {
        const Attendee &row = state.attendees[i];
        if (row.eid == eid && row.pid == pid) {
            found = true;
            continue;
        }
        kept.push_back(row);
    }
    state.attendees.swap(kept);
    return found;
}

int party_size(State &state, const std::string &eid) {
    int total = 0;
    for (std::size_t i = 0; i < state.attendees.size(); ++i) {
        if (state.attendees[i].eid == eid) {
            ++total;
        }
    }
    return total;
}
