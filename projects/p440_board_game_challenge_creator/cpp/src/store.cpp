#include "app.hpp"

using namespace std;

State make_state() {
    State state;
    return state;
}

Challenge make_challenge(const string &cid, const string &name,
    int minp, int maxp, int difficulty, const string &mode,
    int target, int budget) {
    Challenge challenge;
    challenge.id = cid;
    challenge.name = name;
    challenge.minp = minp;
    challenge.maxp = maxp;
    challenge.difficulty = difficulty;
    challenge.mode = mode;
    challenge.target = target;
    challenge.budget = budget;
    return challenge;
}

void put_challenge(State &state, const Challenge &challenge) {
    if (state.challenges.find(challenge.id) != state.challenges.end()) {
        throw ParseError("DUP_ID");
    }
    state.challenges[challenge.id] = challenge;
    state.history[challenge.id] = vector<Action>();
}

Challenge *find_challenge(State &state, const string &cid) {
    map<string, Challenge>::iterator found = state.challenges.find(cid);
    if (found == state.challenges.end()) {
        return nullptr;
    }
    return &(found->second);
}

Challenge &require_challenge(State &state, const string &cid) {
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == nullptr) {
        throw ParseError("UNKNOWN_ID");
    }
    return *challenge;
}

void put_mission(Challenge &challenge, const Mission &mission) {
    if (challenge.missions.find(mission.id) != challenge.missions.end()) {
        throw ParseError("DUP_MISSION");
    }
    challenge.missions[mission.id] = mission;
    challenge.mission_order.push_back(mission.id);
}

void put_play(Challenge &challenge, const Play &play) {
    if (challenge.plays.find(play.pid) != challenge.plays.end()) {
        throw ParseError("DUP_PLAYER");
    }
    challenge.plays[play.pid] = play;
    challenge.play_order.push_back(play.pid);
}

void remove_challenge(State &state, const string &cid) {
    state.challenges.erase(cid);
    state.history.erase(cid);
}

void remove_mission(Challenge &challenge, const string &mid) {
    challenge.missions.erase(mid);
    for (size_t i = 0; i < challenge.mission_order.size(); i += 1) {
        if (challenge.mission_order[i] == mid) {
            challenge.mission_order.erase(challenge.mission_order.begin() + i);
            break;
        }
    }
}

void remove_play(Challenge &challenge, const string &pid) {
    challenge.plays.erase(pid);
    for (size_t i = 0; i < challenge.play_order.size(); i += 1) {
        if (challenge.play_order[i] == pid) {
            challenge.play_order.erase(challenge.play_order.begin() + i);
            break;
        }
    }
}

int play_count(const Challenge &challenge) {
    return static_cast<int>(challenge.play_order.size());
}
