#include "app.hpp"

namespace dungeon {

State new_state() {
    State state;
    state.has_hero = false;
    state.hero.maxhp = 0;
    state.hero.hp = 0;
    state.hero.alive = 0;
    return state;
}

Hero make_hero(int maxhp, int atk, int defense, int potions) {
    Hero hero;
    hero.maxhp = maxhp;
    hero.hp = maxhp;
    hero.atk = atk;
    hero.def = defense;
    hero.gold = 0;
    hero.keys = 0;
    hero.potions = potions;
    hero.alive = 1;
    hero.room = "entrance";
    return hero;
}

Room make_room(const std::string &rid, int depth, int ehp, int eatk, int gold, int key, int hidden) {
    Room room;
    room.id = rid;
    room.depth = depth;
    room.ehp = ehp;
    room.emax = ehp;
    room.eatk = eatk;
    room.gold = gold;
    room.key = key;
    room.hidden = hidden;
    room.cleared = ehp == 0 ? 1 : 0;
    return room;
}

Snapshot clone_state(const State &state) {
    Snapshot snap;
    snap.hero = state.hero;
    for (auto it = state.rooms.begin(); it != state.rooms.end(); ++it) {
        snap.rooms[it->first] = it->second;
    }
    return snap;
}

void restore_state(State &state, const Snapshot &snap) {
    state.hero = snap.hero;
    state.has_hero = true;
    state.rooms = snap.rooms;
}

Room *find_room(State &state, const std::string &rid) {
    auto it = state.rooms.find(rid);
    if (it == state.rooms.end()) {
        return nullptr;
    }
    return &it->second;
}

bool room_exists(State &state, const std::string &rid) {
    return state.rooms.find(rid) != state.rooms.end();
}

std::vector<std::string> all_ids(State &state) {
    std::vector<std::string> ids;
    for (auto it = state.rooms.begin(); it != state.rooms.end(); ++it) {
        ids.push_back(it->first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

bool can_add_room(State &state) {
    return static_cast<int>(state.rooms.size()) < MAX_ROOMS;
}

void add_room(State &state, const Room &room) {
    state.rooms[room.id] = room;
}

bool remove_room(State &state, const std::string &rid) {
    auto it = state.rooms.find(rid);
    if (it == state.rooms.end()) {
        return false;
    }
    state.rooms.erase(it);
    for (auto room = state.rooms.begin(); room != state.rooms.end(); ++room) {
        std::vector<std::string> &links = room->second.links;
        auto found = std::find(links.begin(), links.end(), rid);
        if (found != links.end()) {
            links.erase(found);
        }
    }
    return true;
}

bool linked(const Room &room, const std::string &rid) {
    return std::find(room.links.begin(), room.links.end(), rid) != room.links.end();
}

void link_rooms(State &state, const std::string &left, const std::string &right) {
    Room &first = state.rooms[left];
    Room &second = state.rooms[right];
    first.links.push_back(right);
    std::sort(first.links.begin(), first.links.end());
    second.links.push_back(left);
    std::sort(second.links.begin(), second.links.end());
}

bool link_capacity_ok(State &state, const std::string &rid) {
    return static_cast<int>(state.rooms[rid].links.size()) < MAX_LINKS;
}

}
