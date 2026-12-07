#include "app.h"

static const char *blocked(Game *game) {
    if (!game->ready) {
        return "ERR STATE";
    }
    if (game->dead) {
        return "ERR DEAD";
    }
    if (!can_record(game)) {
        return "ERR LIMIT";
    }
    return NULL;
}

void add_room(Game *game, const char *id, int depth, int threat, int reward) {
    const char *problem = blocked(game);
    if (problem != NULL) {
        printf("%s\n", problem);
        return;
    }
    if (find_room(game, id) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (game->room_count >= game->capacity) {
        printf("ERR FULL\n");
        return;
    }
    Room room;
    copy_id(room.id, id);
    room.depth = depth;
    room.threat = threat;
    room.reward = reward;
    room.status = STATUS_UNEXPLORED;
    insert_room(game, &room);
    record_add(game, id);
    printf("OK ADD %s\n", id);
}

void update_room(Game *game, const char *id, int threat, int reward) {
    const char *problem = blocked(game);
    if (problem != NULL) {
        printf("%s\n", problem);
        return;
    }
    Room *room = find_room(game, id);
    if (room == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (room->status != STATUS_UNEXPLORED) {
        printf("ERR STATE\n");
        return;
    }
    record_update(game, room);
    room->threat = threat;
    room->reward = reward;
    printf("OK UPDATE %s\n", id);
}

void remove_room_command(Game *game, const char *id) {
    const char *problem = blocked(game);
    if (problem != NULL) {
        printf("%s\n", problem);
        return;
    }
    Room *room = find_room(game, id);
    if (room == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    Room snapshot = *room;
    remove_room(game, id, &snapshot);
    record_remove(game, &snapshot);
    printf("OK REMOVE %s\n", id);
}

void delve(Game *game, const char *id, long long power) {
    const char *problem = blocked(game);
    if (problem != NULL) {
        printf("%s\n", problem);
        return;
    }
    Room *room = find_room(game, id);
    if (room == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (room->status != STATUS_UNEXPLORED) {
        printf("ERR STATE\n");
        return;
    }
    record_delve(game, room, game->gold, game->hp, game->dead);
    int loot = 0;
    int damage = 0;
    const char *result;
    if (power >= (long long)room->threat) {
        loot = room->reward + room->depth * 10;
        damage = room->threat / 4;
        room->status = STATUS_CLEARED;
        game->gold += loot;
        result = "CLEARED";
    } else {
        damage = room->threat - (int)power;
        if (damage < 1) {
            damage = 1;
        }
        room->status = STATUS_FAILED;
        result = "FAILED";
    }
    game->hp -= damage;
    if (game->hp <= 0) {
        game->hp = 0;
        game->dead = true;
    }
    printf("OK %s %s +%d -%d gold=%d hp=%d\n", result, id, loot, damage, game->gold, game->hp);
}
