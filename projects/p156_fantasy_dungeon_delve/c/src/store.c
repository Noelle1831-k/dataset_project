#include "app.h"

void reset_game(Game *game, int gold, int hp, int capacity) {
    game->ready = true;
    game->gold = gold;
    game->hp = hp;
    game->capacity = capacity;
    game->dead = false;
    game->room_count = 0;
    game->history_count = 0;
}

Room *find_room(Game *game, const char *id) {
    for (int index = 0; index < game->room_count; index += 1) {
        if (strcmp(game->rooms[index].id, id) == 0) {
            return &game->rooms[index];
        }
    }
    return NULL;
}

int insert_room(Game *game, const Room *room) {
    int index = 0;
    while (index < game->room_count && strcmp(game->rooms[index].id, room->id) < 0) {
        index += 1;
    }
    if (index < game->room_count && strcmp(game->rooms[index].id, room->id) == 0) {
        return 0;
    }
    for (int position = game->room_count; position > index; position -= 1) {
        game->rooms[position] = game->rooms[position - 1];
    }
    game->rooms[index] = *room;
    game->room_count += 1;
    return 1;
}

int remove_room(Game *game, const char *id, Room *removed) {
    for (int index = 0; index < game->room_count; index += 1) {
        if (strcmp(game->rooms[index].id, id) == 0) {
            *removed = game->rooms[index];
            for (int position = index; position + 1 < game->room_count; position += 1) {
                game->rooms[position] = game->rooms[position + 1];
            }
            game->room_count -= 1;
            return 1;
        }
    }
    return 0;
}

int count_status(const Game *game, int status) {
    int total = 0;
    for (int index = 0; index < game->room_count; index += 1) {
        if (game->rooms[index].status == status) {
            total += 1;
        }
    }
    return total;
}
