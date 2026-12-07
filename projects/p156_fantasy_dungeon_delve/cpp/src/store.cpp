#include "app.hpp"

using namespace std;

Game new_game() {
    return Game();
}

void reset_game(Game &game, int gold, int hp, int capacity) {
    game.ready = true;
    game.gold = gold;
    game.hp = hp;
    game.capacity = capacity;
    game.dead = false;
    game.rooms.clear();
    game.history.clear();
}

Room *find_room(Game &game, const string &id) {
    for (size_t i = 0; i < game.rooms.size(); i += 1) {
        if (game.rooms[i].id == id) {
            return &game.rooms[i];
        }
    }
    return nullptr;
}

bool insert_room(Game &game, const Room &room) {
    size_t index = 0;
    while (index < game.rooms.size() && game.rooms[index].id < room.id) {
        index += 1;
    }
    if (index < game.rooms.size() && game.rooms[index].id == room.id) {
        return false;
    }
    game.rooms.insert(game.rooms.begin() + index, room);
    return true;
}

bool remove_room(Game &game, const string &id, Room &removed) {
    for (size_t i = 0; i < game.rooms.size(); i += 1) {
        if (game.rooms[i].id == id) {
            removed = game.rooms[i];
            game.rooms.erase(game.rooms.begin() + i);
            return true;
        }
    }
    return false;
}

int count_status(const Game &game, int status) {
    int total = 0;
    for (const Room &room : game.rooms) {
        if (room.status == status) {
            total += 1;
        }
    }
    return total;
}
