#include "app.h"

void state_init(State *state) {
    int i;
    memset(state, 0, sizeof(State));
    strcpy(state->hero.room, "entrance");
    for (i = 0; i < MAX_ROOMS; i++) {
        state->rooms[i].nlinks = 0;
    }
}

void hero_init(Hero *hero, int maxhp, int atk, int def, int potions) {
    hero->maxhp = maxhp;
    hero->hp = maxhp;
    hero->atk = atk;
    hero->def = def;
    hero->gold = 0;
    hero->keys = 0;
    hero->potions = potions;
    hero->alive = 1;
    strcpy(hero->room, "entrance");
}

void state_reset(State *state, int maxhp, int atk, int def, int potions) {
    hero_init(&state->hero, maxhp, atk, def, potions);
    state->has_hero = 1;
    state->nrooms = 0;
    state->nhistory = 0;
    state->hstart = 0;
}

Room *find_room(State *state, const char *rid) {
    int i;
    for (i = 0; i < state->nrooms; i++) {
        if (strcmp(state->rooms[i].id, rid) == 0) {
            return &state->rooms[i];
        }
    }
    return NULL;
}

int room_exists(State *state, const char *rid) {
    return find_room(state, rid) != NULL;
}

int room_count(State *state) {
    return state->nrooms;
}

void sorted_ids(State *state, char ids[][MAX_ID_LEN + 1], int *count) {
    int i;
    int j;
    char temp[MAX_ID_LEN + 1];
    for (i = 0; i < state->nrooms; i++) {
        strcpy(ids[i], state->rooms[i].id);
    }
    for (i = 1; i < state->nrooms; i++) {
        strcpy(temp, ids[i]);
        j = i - 1;
        while (j >= 0 && strcmp(ids[j], temp) > 0) {
            strcpy(ids[j + 1], ids[j]);
            j--;
        }
        strcpy(ids[j + 1], temp);
    }
    *count = state->nrooms;
}

int can_add_room(State *state) {
    return state->nrooms < MAX_ROOMS;
}

void add_room(State *state, const Room *room) {
    if (state->nrooms >= MAX_ROOMS) {
        return;
    }
    state->rooms[state->nrooms] = *room;
    state->nrooms++;
}

int remove_room(State *state, const char *rid) {
    int index = -1;
    int i;
    int j;
    for (i = 0; i < state->nrooms; i++) {
        if (strcmp(state->rooms[i].id, rid) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return 0;
    }
    for (i = index; i + 1 < state->nrooms; i++) {
        state->rooms[i] = state->rooms[i + 1];
    }
    state->nrooms--;
    for (i = 0; i < state->nrooms; i++) {
        Room *room = &state->rooms[i];
        int kept = 0;
        for (j = 0; j < room->nlinks; j++) {
            if (strcmp(room->links[j], rid) != 0) {
                strcpy(room->links[kept], room->links[j]);
                kept++;
            }
        }
        room->nlinks = kept;
    }
    return 1;
}

int linked(const Room *room, const char *rid) {
    int i;
    for (i = 0; i < room->nlinks; i++) {
        if (strcmp(room->links[i], rid) == 0) {
            return 1;
        }
    }
    return 0;
}

void link_rooms(State *state, const char *left, const char *right) {
    Room *first = find_room(state, left);
    Room *second = find_room(state, right);
    int pos;
    if (first == NULL || second == NULL) {
        return;
    }
    if (first->nlinks < MAX_LINKS) {
        strcpy(first->links[first->nlinks], right);
        first->nlinks++;
    }
    if (second->nlinks < MAX_LINKS) {
        strcpy(second->links[second->nlinks], left);
        second->nlinks++;
    }
    for (pos = 1; pos < first->nlinks; pos++) {
        char temp[MAX_ID_LEN + 1];
        strcpy(temp, first->links[pos]);
        int j = pos - 1;
        while (j >= 0 && strcmp(first->links[j], temp) > 0) {
            strcpy(first->links[j + 1], first->links[j]);
            j--;
        }
        strcpy(first->links[j + 1], temp);
    }
    for (pos = 1; pos < second->nlinks; pos++) {
        char temp[MAX_ID_LEN + 1];
        strcpy(temp, second->links[pos]);
        int j = pos - 1;
        while (j >= 0 && strcmp(second->links[j], temp) > 0) {
            strcpy(second->links[j + 1], second->links[j]);
            j--;
        }
        strcpy(second->links[j + 1], temp);
    }
}

int link_capacity_ok(State *state, const char *rid) {
    Room *room = find_room(state, rid);
    if (room == NULL) {
        return 0;
    }
    return room->nlinks < MAX_LINKS;
}

void snapshot_state(const State *state, Snapshot *snap) {
    int i;
    snap->hero = state->hero;
    snap->nrooms = state->nrooms;
    for (i = 0; i < state->nrooms; i++) {
        snap->rooms[i] = state->rooms[i];
    }
}

void restore_state(State *state, const Snapshot *snap) {
    int i;
    state->hero = snap->hero;
    state->nrooms = snap->nrooms;
    for (i = 0; i < snap->nrooms; i++) {
        state->rooms[i] = snap->rooms[i];
    }
}
