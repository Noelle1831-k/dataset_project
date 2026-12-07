#include "app.h"

static void fail_out(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

static void loot_room(Hero *hero, Room *room) {
    hero->gold += room->gold;
    room->gold = 0;
    if (room->key != 0) {
        hero->keys += 1;
        room->key = 0;
    }
    room->cleared = 1;
}

static void room_add(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    int depth = 0;
    int ehp = 0;
    int eatk = 0;
    int gold = 0;
    int key = 0;
    int hidden = 0;
    Room room;
    if (nargs != 7) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    if (!valid_id(args[0])) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!can_add_room(state)) {
        fail_out(out, cap, "CAPACITY");
        return;
    }
    if (room_exists(state, args[0])) {
        fail_out(out, cap, "ROOM_EXISTS");
        return;
    }
    if (!in_range(args[1], 1, 99, &depth)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!in_range(args[2], 0, 9999, &ehp)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!in_range(args[3], 0, 999, &eatk)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!in_range(args[4], 0, 9999, &gold)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!in_range(args[5], 0, 1, &key)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!in_range(args[6], 0, 1, &hidden)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    history_push(state);
    memset(&room, 0, sizeof(Room));
    strcpy(room.id, args[0]);
    room.depth = depth;
    room.ehp = ehp;
    room.emax = ehp;
    room.eatk = eatk;
    room.gold = gold;
    room.key = key;
    room.hidden = hidden;
    room.cleared = ehp == 0 ? 1 : 0;
    room.nlinks = 0;
    add_room(state, &room);
    snprintf(out, cap, "OK ROOM ADD %s", args[0]);
}

static void room_set(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    Room *room;
    char field[MAX_TOKEN_LEN];
    int low = 0;
    int high = 0;
    int value = 0;
    int i;
    if (nargs != 3) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    if (!valid_id(args[0])) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    room = find_room(state, args[0]);
    if (room == NULL) {
        fail_out(out, cap, "ROOM_NOT_FOUND");
        return;
    }
    upper_copy(args[1], field, sizeof(field));
    for (i = 0; field[i] != '\0'; i++) {
        if (field[i] >= 'A' && field[i] <= 'Z') {
            field[i] = (char)(field[i] - 'A' + 'a');
        }
    }
    if (strcmp(field, "depth") == 0) {
        low = 1;
        high = 99;
    } else if (strcmp(field, "ehp") == 0) {
        low = 0;
        high = 9999;
    } else if (strcmp(field, "eatk") == 0) {
        low = 0;
        high = 999;
    } else if (strcmp(field, "gold") == 0) {
        low = 0;
        high = 9999;
    } else if (strcmp(field, "key") == 0 || strcmp(field, "hidden") == 0) {
        low = 0;
        high = 1;
    } else {
        fail_out(out, cap, "BAD_FIELD");
        return;
    }
    if (!in_range(args[2], low, high, &value)) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    history_push(state);
    if (strcmp(field, "depth") == 0) {
        room->depth = value;
    } else if (strcmp(field, "ehp") == 0) {
        room->ehp = value;
        if (value > room->emax) {
            room->emax = value;
        }
        room->cleared = value == 0 ? 1 : 0;
    } else if (strcmp(field, "eatk") == 0) {
        room->eatk = value;
    } else if (strcmp(field, "gold") == 0) {
        room->gold = value;
    } else if (strcmp(field, "key") == 0) {
        room->key = value;
    } else {
        room->hidden = value;
    }
    snprintf(out, cap, "OK ROOM SET %s %s=%d", args[0], field, value);
}

static void room_del(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    if (nargs != 1) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    if (!valid_id(args[0])) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!room_exists(state, args[0])) {
        fail_out(out, cap, "ROOM_NOT_FOUND");
        return;
    }
    if (strcmp(state->hero.room, args[0]) == 0) {
        fail_out(out, cap, "HERO_PRESENT");
        return;
    }
    history_push(state);
    remove_room(state, args[0]);
    snprintf(out, cap, "OK ROOM DEL %s", args[0]);
}

static void room_link(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    Room *first;
    if (nargs != 2) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (strcmp(args[0], args[1]) == 0) {
        fail_out(out, cap, "SELF_LINK");
        return;
    }
    if (!room_exists(state, args[0]) || !room_exists(state, args[1])) {
        fail_out(out, cap, "ROOM_NOT_FOUND");
        return;
    }
    first = find_room(state, args[0]);
    if (linked(first, args[1])) {
        fail_out(out, cap, "LINK_EXISTS");
        return;
    }
    if (!link_capacity_ok(state, args[0]) || !link_capacity_ok(state, args[1])) {
        fail_out(out, cap, "CAPACITY");
        return;
    }
    history_push(state);
    link_rooms(state, args[0], args[1]);
    snprintf(out, cap, "OK ROOM LINK %s %s", args[0], args[1]);
}

void run_room(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    char op[MAX_TOKEN_LEN];
    if (!state->has_hero) {
        fail_out(out, cap, "NO_INIT");
        return;
    }
    if (state->hero.alive == 0) {
        fail_out(out, cap, "HERO_DEAD");
        return;
    }
    if (nargs == 0) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    upper_copy(args[0], op, sizeof(op));
    if (strcmp(op, "ADD") == 0) {
        room_add(state, &args[1], nargs - 1, out, cap);
    } else if (strcmp(op, "SET") == 0) {
        room_set(state, &args[1], nargs - 1, out, cap);
    } else if (strcmp(op, "DEL") == 0) {
        room_del(state, &args[1], nargs - 1, out, cap);
    } else if (strcmp(op, "LINK") == 0) {
        room_link(state, &args[1], nargs - 1, out, cap);
    } else {
        fail_out(out, cap, "BAD_CMD");
    }
}

static int reachable(State *state, const Hero *hero, const Room *room) {
    Room *current;
    if (strcmp(hero->room, "entrance") == 0) {
        return room->depth == 1;
    }
    current = find_room(state, hero->room);
    if (current == NULL) {
        return 0;
    }
    return linked(current, room->id);
}

void move_hero(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    Hero *hero = &state->hero;
    Room *room;
    if (nargs != 1) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    if (hero->alive == 0) {
        fail_out(out, cap, "HERO_DEAD");
        return;
    }
    if (!valid_id(args[0])) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    if (!room_exists(state, args[0])) {
        fail_out(out, cap, "ROOM_NOT_FOUND");
        return;
    }
    if (strcmp(hero->room, args[0]) == 0) {
        fail_out(out, cap, "BAD_ARG");
        return;
    }
    room = find_room(state, args[0]);
    if (!reachable(state, hero, room)) {
        fail_out(out, cap, "NO_LINK");
        return;
    }
    if (room->hidden != 0 && hero->keys < 1) {
        fail_out(out, cap, "LOCKED");
        return;
    }
    history_push(state);
    if (room->hidden != 0) {
        hero->keys -= 1;
    }
    strcpy(hero->room, args[0]);
    if (room->ehp == 0) {
        loot_room(hero, room);
    }
    snprintf(out, cap, "OK MOVE %s gold=%d keys=%d hp=%d", args[0], hero->gold, hero->keys, hero->hp);
}

void fight(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    Hero *hero = &state->hero;
    Room *room;
    int rounds = 0;
    (void)args;
    if (nargs != 0) {
        fail_out(out, cap, "BAD_CMD");
        return;
    }
    if (hero->alive == 0) {
        fail_out(out, cap, "HERO_DEAD");
        return;
    }
    if (strcmp(hero->room, "entrance") == 0) {
        fail_out(out, cap, "NOT_IN_ROOM");
        return;
    }
    room = find_room(state, hero->room);
    if (room == NULL) {
        fail_out(out, cap, "ROOM_NOT_FOUND");
        return;
    }
    if (room->ehp <= 0) {
        fail_out(out, cap, "NO_ENEMY");
        return;
    }
    history_push(state);
    while (room->ehp > 0) {
        int damage;
        rounds++;
        room->ehp -= hero->atk;
        if (room->ehp <= 0) {
            room->ehp = 0;
            break;
        }
        damage = room->eatk - hero->def;
        if (damage < 1) {
            damage = 1;
        }
        hero->hp -= damage;
        if (hero->hp <= 0) {
            hero->hp = 0;
            hero->alive = 0;
            snprintf(out, cap, "OK FIGHT LOSE rounds=%d hp=0", rounds);
            return;
        }
    }
    room->cleared = 1;
    loot_room(hero, room);
    snprintf(out, cap, "OK FIGHT WIN rounds=%d hp=%d gold=%d keys=%d",
             rounds, hero->hp, hero->gold, hero->keys);
}
