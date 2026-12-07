#include "app.hpp"

using namespace std;

string blocked(Game &game) {
    if (!game.ready) {
        return "ERR STATE";
    }
    if (game.dead) {
        return "ERR DEAD";
    }
    if (!can_record(game)) {
        return "ERR LIMIT";
    }
    return "";
}

string add_room(Game &game, const string &id, int depth, int threat, int reward) {
    string problem = blocked(game);
    if (!problem.empty()) {
        return problem;
    }
    if (find_room(game, id) != nullptr) {
        return "ERR EXISTS";
    }
    if (static_cast<int>(game.rooms.size()) >= game.capacity) {
        return "ERR FULL";
    }
    Room room;
    room.id = id;
    room.depth = depth;
    room.threat = threat;
    room.reward = reward;
    insert_room(game, room);
    record_add(game, id);
    return "OK ADD " + id;
}

string update_room(Game &game, const string &id, int threat, int reward) {
    string problem = blocked(game);
    if (!problem.empty()) {
        return problem;
    }
    Room *room = find_room(game, id);
    if (room == nullptr) {
        return "ERR NOTFOUND";
    }
    if (room->status != STATUS_UNEXPLORED) {
        return "ERR STATE";
    }
    record_update(game, *room);
    room->threat = threat;
    room->reward = reward;
    return "OK UPDATE " + id;
}

string remove_room_command(Game &game, const string &id) {
    string problem = blocked(game);
    if (!problem.empty()) {
        return problem;
    }
    Room *room = find_room(game, id);
    if (room == nullptr) {
        return "ERR NOTFOUND";
    }
    Room snapshot = *room;
    remove_room(game, id, snapshot);
    record_remove(game, snapshot);
    return "OK REMOVE " + id;
}

string delve(Game &game, const string &id, long long power) {
    string problem = blocked(game);
    if (!problem.empty()) {
        return problem;
    }
    Room *room = find_room(game, id);
    if (room == nullptr) {
        return "ERR NOTFOUND";
    }
    if (room->status != STATUS_UNEXPLORED) {
        return "ERR STATE";
    }
    record_delve(game, *room, game.gold, game.hp, game.dead);
    int loot = 0;
    int damage = 0;
    string result;
    if (power >= room->threat) {
        loot = room->reward + room->depth * 10;
        damage = room->threat / 4;
        room->status = STATUS_CLEARED;
        game.gold += loot;
        result = "CLEARED";
    } else {
        damage = room->threat - static_cast<int>(power);
        if (damage < 1) {
            damage = 1;
        }
        room->status = STATUS_FAILED;
        result = "FAILED";
    }
    game.hp -= damage;
    if (game.hp <= 0) {
        game.hp = 0;
        game.dead = true;
    }
    return "OK " + result + " " + id + " +" + to_string(loot) + " -" + to_string(damage)
        + " gold=" + to_string(game.gold) + " hp=" + to_string(game.hp);
}
