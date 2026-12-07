#include "app.hpp"

using namespace std;

bool can_record(const Game &game) {
    return game.history.size() < static_cast<size_t>(HISTORY_LIMIT);
}

void record_add(Game &game, const string &id) {
    Action action;
    action.kind = "add";
    action.id = id;
    game.history.push_back(action);
}

void record_update(Game &game, const Room &room) {
    Action action;
    action.kind = "update";
    action.id = room.id;
    action.threat = room.threat;
    action.reward = room.reward;
    game.history.push_back(action);
}

void record_remove(Game &game, const Room &room) {
    Action action;
    action.kind = "remove";
    action.id = room.id;
    action.room = room;
    game.history.push_back(action);
}

void record_delve(Game &game, const Room &room, int gold, int hp, bool dead) {
    Action action;
    action.kind = "delve";
    action.id = room.id;
    action.status = room.status;
    action.gold = gold;
    action.hp = hp;
    action.dead = dead ? 1 : 0;
    game.history.push_back(action);
}

string undo(Game &game) {
    if (game.history.empty()) {
        return "ERR LIMIT";
    }
    Action action = game.history.back();
    game.history.pop_back();
    if (action.kind == "add") {
        Room removed;
        remove_room(game, action.id, removed);
    } else if (action.kind == "update") {
        Room *room = find_room(game, action.id);
        if (room == nullptr) {
            return "ERR STATE";
        }
        room->threat = action.threat;
        room->reward = action.reward;
    } else if (action.kind == "remove") {
        insert_room(game, action.room);
    } else if (action.kind == "delve") {
        Room *room = find_room(game, action.id);
        if (room == nullptr) {
            return "ERR STATE";
        }
        room->status = action.status;
        game.gold = action.gold;
        game.hp = action.hp;
        game.dead = action.dead != 0;
    } else {
        return "ERR STATE";
    }
    string label = action.kind;
    for (char &ch : label) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    return "OK UNDO " + label + " " + action.id;
}
