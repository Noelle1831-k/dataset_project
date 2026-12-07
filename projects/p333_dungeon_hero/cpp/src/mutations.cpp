#include "app.hpp"

#include <cctype>

namespace dungeon {

std::string fail(const std::string &code) {
    return "ERR " + code;
}

void loot_room(Hero &hero, Room &room) {
    hero.gold += room.gold;
    room.gold = 0;
    if (room.key != 0) {
        hero.keys += 1;
        room.key = 0;
    }
    room.cleared = 1;
}

static std::string room_add(State &state, const std::vector<std::string> &args) {
    if (args.size() != 7) {
        return fail("BAD_CMD");
    }
    const std::string &rid = args[0];
    if (!valid_id(rid)) {
        return fail("BAD_ARG");
    }
    if (!can_add_room(state)) {
        return fail("CAPACITY");
    }
    if (room_exists(state, rid)) {
        return fail("ROOM_EXISTS");
    }
    int depth = 0;
    int ehp = 0;
    int eatk = 0;
    int gold = 0;
    int key = 0;
    int hidden = 0;
    bool ok = in_range(args[1], 1, 99, depth);
    ok = in_range(args[2], 0, 9999, ehp) && ok;
    ok = in_range(args[3], 0, 999, eatk) && ok;
    ok = in_range(args[4], 0, 9999, gold) && ok;
    ok = in_range(args[5], 0, 1, key) && ok;
    ok = in_range(args[6], 0, 1, hidden) && ok;
    if (!ok) {
        return fail("BAD_ARG");
    }
    history_push(state);
    add_room(state, make_room(rid, depth, ehp, eatk, gold, key, hidden));
    return "OK ROOM ADD " + rid;
}

static std::string room_set(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("BAD_CMD");
    }
    const std::string &rid = args[0];
    if (!valid_id(rid)) {
        return fail("BAD_ARG");
    }
    Room *room = find_room(state, rid);
    if (room == nullptr) {
        return fail("ROOM_NOT_FOUND");
    }
    std::string field = args[1];
    for (size_t i = 0; i < field.size(); i++) {
        field[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(field[i])));
    }
    int low = 0;
    int high = 0;
    if (field == "depth") {
        low = 1;
        high = 99;
    } else if (field == "ehp") {
        low = 0;
        high = 9999;
    } else if (field == "eatk") {
        low = 0;
        high = 999;
    } else if (field == "gold") {
        low = 0;
        high = 9999;
    } else if (field == "key" || field == "hidden") {
        low = 0;
        high = 1;
    } else {
        return fail("BAD_FIELD");
    }
    int value = 0;
    if (!in_range(args[2], low, high, value)) {
        return fail("BAD_ARG");
    }
    history_push(state);
    if (field == "depth") {
        room->depth = value;
    } else if (field == "ehp") {
        room->ehp = value;
        if (value > room->emax) {
            room->emax = value;
        }
        room->cleared = value == 0 ? 1 : 0;
    } else if (field == "eatk") {
        room->eatk = value;
    } else if (field == "gold") {
        room->gold = value;
    } else if (field == "key") {
        room->key = value;
    } else {
        room->hidden = value;
    }
    return "OK ROOM SET " + rid + " " + field + "=" + std::to_string(value);
}

static std::string room_del(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return fail("BAD_CMD");
    }
    const std::string &rid = args[0];
    if (!valid_id(rid)) {
        return fail("BAD_ARG");
    }
    if (!room_exists(state, rid)) {
        return fail("ROOM_NOT_FOUND");
    }
    if (state.hero.room == rid) {
        return fail("HERO_PRESENT");
    }
    history_push(state);
    remove_room(state, rid);
    return "OK ROOM DEL " + rid;
}

static std::string room_link(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return fail("BAD_CMD");
    }
    const std::string &left = args[0];
    const std::string &right = args[1];
    if (!valid_id(left) || !valid_id(right)) {
        return fail("BAD_ARG");
    }
    if (left == right) {
        return fail("SELF_LINK");
    }
    if (!room_exists(state, left) || !room_exists(state, right)) {
        return fail("ROOM_NOT_FOUND");
    }
    Room *first = find_room(state, left);
    if (linked(*first, right)) {
        return fail("LINK_EXISTS");
    }
    if (!link_capacity_ok(state, left) || !link_capacity_ok(state, right)) {
        return fail("CAPACITY");
    }
    history_push(state);
    link_rooms(state, left, right);
    return "OK ROOM LINK " + left + " " + right;
}

std::string run_room(State &state, const std::vector<std::string> &args) {
    if (!state.has_hero) {
        return fail("NO_INIT");
    }
    if (state.hero.alive == 0) {
        return fail("HERO_DEAD");
    }
    if (args.empty()) {
        return fail("BAD_CMD");
    }
    std::string op = upper_text(args[0]);
    std::vector<std::string> rest(args.begin() + 1, args.end());
    if (op == "ADD") {
        return room_add(state, rest);
    }
    if (op == "SET") {
        return room_set(state, rest);
    }
    if (op == "DEL") {
        return room_del(state, rest);
    }
    if (op == "LINK") {
        return room_link(state, rest);
    }
    return fail("BAD_CMD");
}

static bool reachable(State &state, const Hero &hero, const Room &room) {
    if (hero.room == "entrance") {
        return room.depth == 1;
    }
    Room *current = find_room(state, hero.room);
    if (current == nullptr) {
        return false;
    }
    return linked(*current, room.id);
}

std::string move_hero(State &state, const std::vector<std::string> &args) {
    Hero &hero = state.hero;
    if (args.size() != 1) {
        return fail("BAD_CMD");
    }
    if (hero.alive == 0) {
        return fail("HERO_DEAD");
    }
    const std::string &rid = args[0];
    if (!valid_id(rid)) {
        return fail("BAD_ARG");
    }
    if (!room_exists(state, rid)) {
        return fail("ROOM_NOT_FOUND");
    }
    if (hero.room == rid) {
        return fail("BAD_ARG");
    }
    Room *room = find_room(state, rid);
    if (!reachable(state, hero, *room)) {
        return fail("NO_LINK");
    }
    if (room->hidden != 0 && hero.keys < 1) {
        return fail("LOCKED");
    }
    history_push(state);
    if (room->hidden != 0) {
        hero.keys -= 1;
    }
    hero.room = rid;
    if (room->ehp == 0) {
        loot_room(hero, *room);
    }
    std::string line = "OK MOVE " + rid + " gold=" + std::to_string(hero.gold);
    line += " keys=" + std::to_string(hero.keys) + " hp=" + std::to_string(hero.hp);
    return line;
}

std::string fight(State &state, const std::vector<std::string> &args) {
    Hero &hero = state.hero;
    if (!args.empty()) {
        return fail("BAD_CMD");
    }
    if (hero.alive == 0) {
        return fail("HERO_DEAD");
    }
    if (hero.room == "entrance") {
        return fail("NOT_IN_ROOM");
    }
    Room *room = find_room(state, hero.room);
    if (room == nullptr) {
        return fail("ROOM_NOT_FOUND");
    }
    if (room->ehp <= 0) {
        return fail("NO_ENEMY");
    }
    history_push(state);
    int rounds = 0;
    while (room->ehp > 0) {
        rounds++;
        room->ehp -= hero.atk;
        if (room->ehp <= 0) {
            room->ehp = 0;
            break;
        }
        int damage = room->eatk - hero.def;
        if (damage < 1) {
            damage = 1;
        }
        hero.hp -= damage;
        if (hero.hp <= 0) {
            hero.hp = 0;
            hero.alive = 0;
            return "OK FIGHT LOSE rounds=" + std::to_string(rounds) + " hp=0";
        }
    }
    room->cleared = 1;
    loot_room(hero, *room);
    std::string line = "OK FIGHT WIN rounds=" + std::to_string(rounds);
    line += " hp=" + std::to_string(hero.hp) + " gold=" + std::to_string(hero.gold);
    line += " keys=" + std::to_string(hero.keys);
    return line;
}

}
