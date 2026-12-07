#include "common.hpp"

namespace engine {

using namespace std;

void Repository::reset(i64 maxhpArg, i64 focusArg) {
    rooms.clear();
    maxhp = maxhpArg;
    focusCap = focusArg;
    hp = maxhpArg;
    focus = focusArg;
    score = 0;
    turns = 0;
    initialized = true;
}

bool Repository::isFull() const {
    return static_cast<i64>(rooms.size()) >= ROOM_LIMIT;
}

bool Repository::add(const Room &room) {
    if (rooms.count(room.id) != 0) {
        return false;
    }
    rooms[room.id] = room;
    return true;
}

Room *Repository::find(const string &rid) {
    auto it = rooms.find(rid);
    if (it == rooms.end()) {
        return nullptr;
    }
    return &it->second;
}

void Repository::counts(i64 &solved, i64 &openRooms, i64 &locked) const {
    solved = 0;
    openRooms = 0;
    locked = 0;
    for (const auto &entry : rooms) {
        const Room &room = entry.second;
        if (room.state == STATE_SOLVED) {
            solved += 1;
        } else if (room.state == STATE_OPEN) {
            openRooms += 1;
        } else {
            locked += 1;
        }
    }
}

Snapshot Repository::snapshot() const {
    Snapshot snap;
    snap.maxhp = maxhp;
    snap.focusCap = focusCap;
    snap.hp = hp;
    snap.focus = focus;
    snap.score = score;
    snap.turns = turns;
    snap.rooms = rooms;
    return snap;
}

void Repository::restore(const Snapshot &snap) {
    maxhp = snap.maxhp;
    focusCap = snap.focusCap;
    hp = snap.hp;
    focus = snap.focus;
    score = snap.score;
    turns = snap.turns;
    rooms = snap.rooms;
    initialized = true;
}

}  // namespace engine
