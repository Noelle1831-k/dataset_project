#include "app.h"

int can_record(const Game *game) {
    return game->history_count < MAX_HISTORY;
}

void record_add(Game *game, const char *id) {
    Action *action = &game->history[game->history_count];
    action->kind = ACTION_ADD;
    copy_id(action->id, id);
    game->history_count += 1;
}

void record_update(Game *game, const Room *room) {
    Action *action = &game->history[game->history_count];
    action->kind = ACTION_UPDATE;
    copy_id(action->id, room->id);
    action->threat = room->threat;
    action->reward = room->reward;
    game->history_count += 1;
}

void record_remove(Game *game, const Room *room) {
    Action *action = &game->history[game->history_count];
    action->kind = ACTION_REMOVE;
    copy_id(action->id, room->id);
    action->room = *room;
    game->history_count += 1;
}

void record_delve(Game *game, const Room *room, int gold, int hp, bool dead) {
    Action *action = &game->history[game->history_count];
    action->kind = ACTION_DELVE;
    copy_id(action->id, room->id);
    action->status = room->status;
    action->gold = gold;
    action->hp = hp;
    action->dead = dead ? 1 : 0;
    game->history_count += 1;
}

static const char *kind_label(int kind) {
    if (kind == ACTION_ADD) {
        return "ADD";
    }
    if (kind == ACTION_UPDATE) {
        return "UPDATE";
    }
    if (kind == ACTION_REMOVE) {
        return "REMOVE";
    }
    return "DELVE";
}

void undo(Game *game) {
    if (game->history_count == 0) {
        printf("ERR LIMIT\n");
        return;
    }
    game->history_count -= 1;
    Action action = game->history[game->history_count];
    if (action.kind == ACTION_ADD) {
        Room removed;
        remove_room(game, action.id, &removed);
    } else if (action.kind == ACTION_UPDATE) {
        Room *room = find_room(game, action.id);
        if (room == NULL) {
            printf("ERR STATE\n");
            return;
        }
        room->threat = action.threat;
        room->reward = action.reward;
    } else if (action.kind == ACTION_REMOVE) {
        insert_room(game, &action.room);
    } else if (action.kind == ACTION_DELVE) {
        Room *room = find_room(game, action.id);
        if (room == NULL) {
            printf("ERR STATE\n");
            return;
        }
        room->status = action.status;
        game->gold = action.gold;
        game->hp = action.hp;
        game->dead = action.dead != 0;
    }
    printf("OK UNDO %s %s\n", kind_label(action.kind), action.id);
}
