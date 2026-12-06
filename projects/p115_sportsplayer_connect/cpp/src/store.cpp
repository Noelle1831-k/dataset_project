#include "app.hpp"

using namespace std;

Player::Player(const string &pid_value, const string &sport_value,
               int skill_value, int start_value, int end_value)
    : pid(pid_value), sport(sport_value), skill(skill_value),
      start(start_value), end(end_value), games(0) {
}

int Player::overlap(const Player &other) const {
    int left = start > other.start ? start : other.start;
    int right = end < other.end ? end : other.end;
    if (right <= left) {
        return 0;
    }
    return right - left;
}

bool Player::covers(int start_value, int end_value) const {
    if (start > start_value) {
        return false;
    }
    if (end_value > end) {
        return false;
    }
    return true;
}

Session::Session(int sid_value, const string &first_value,
                 const string &second_value, int start_value, int end_value)
    : sid(sid_value), first(first_value), second(second_value),
      start(start_value), end(end_value) {
}

int Session::duration() const {
    return end - start;
}

bool Session::touches(const string &pid) const {
    return first == pid || second == pid;
}

bool Session::clashes(int start_value, int end_value) const {
    int left = start > start_value ? start : start_value;
    int right = end < end_value ? end : end_value;
    return left < right;
}

Store::Store() : next_sid(1) {
}

Player *Store::find(const string &pid) {
    for (int i = 0; i < (int)players.size(); i++) {
        if (players[i].pid == pid) {
            return &players[i];
        }
    }
    return nullptr;
}

int Store::open_slot() const {
    if ((int)players.size() >= MAX_PLAYERS) {
        return -1;
    }
    return (int)players.size();
}

Player *Store::add_player(const string &pid, const string &sport,
                          int skill, int start, int end) {
    if (open_slot() < 0) {
        return nullptr;
    }
    players.push_back(Player(pid, sport, skill, start, end));
    return &players.back();
}

int Store::remove_player(const string &pid) {
    int index = -1;
    for (int i = 0; i < (int)players.size(); i++) {
        if (players[i].pid == pid) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return -1;
    }
    players.erase(players.begin() + index);
    int cancelled = 0;
    int pos = 0;
    while (pos < (int)sessions.size()) {
        Session &session = sessions[pos];
        if (!session.touches(pid)) {
            pos++;
            continue;
        }
        string other = session.first == pid ? session.second : session.first;
        Player *partner = find(other);
        if (partner != nullptr && partner->games > 0) {
            partner->games -= 1;
        }
        sessions.erase(sessions.begin() + pos);
        cancelled += 1;
    }
    return cancelled;
}

int Store::add_session(const string &first, const string &second,
                       int start, int end) {
    if ((int)sessions.size() >= MAX_SESSIONS) {
        return -1;
    }
    int sid = next_sid;
    next_sid += 1;
    sessions.push_back(Session(sid, first, second, start, end));
    return sid;
}

int Store::remove_session(int sid) {
    for (int i = 0; i < (int)sessions.size(); i++) {
        if (sessions[i].sid == sid) {
            sessions.erase(sessions.begin() + i);
            return 1;
        }
    }
    return 0;
}
