#include "app.h"

void format_room(const Room *room, char *out, size_t cap) {
    char joined[400];
    size_t used = 0;
    int i;
    if (room->nlinks == 0) {
        strcpy(joined, "-");
    } else {
        joined[0] = '\0';
        for (i = 0; i < room->nlinks; i++) {
            if (i > 0) {
                used += (size_t)snprintf(joined + used, sizeof(joined) - used, ",");
            }
            used += (size_t)snprintf(joined + used, sizeof(joined) - used, "%s", room->links[i]);
        }
    }
    snprintf(out, cap,
             "ROOM %s depth=%d ehp=%d/%d eatk=%d gold=%d key=%d hidden=%d cleared=%d links=%d:%s",
             room->id, room->depth, room->ehp, room->emax, room->eatk,
             room->gold, room->key, room->hidden, room->cleared, room->nlinks, joined);
}

void state_line(const State *state, char *out, size_t cap) {
    const Hero *hero = &state->hero;
    snprintf(out, cap,
             "STATE hp=%d/%d atk=%d def=%d gold=%d keys=%d potions=%d room=%s alive=%d undoable=%d",
             hero->hp, hero->maxhp, hero->atk, hero->def, hero->gold,
             hero->keys, hero->potions, hero->room, hero->alive, history_depth(state));
}

void run_query(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    char head[MAX_TOKEN_LEN];
    int limit = 0;
    char ids[MAX_ROOMS][MAX_ID_LEN + 1];
    int count = 0;
    size_t used = 0;
    int i;
    char line[512];
    if (!state->has_hero) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    if (nargs == 0) {
        state_line(state, out, cap);
        return;
    }
    upper_copy(args[0], head, sizeof(head));
    if (strcmp(head, "STATE") == 0 && nargs == 1) {
        state_line(state, out, cap);
        return;
    }
    if (strcmp(head, "ALL") == 0 && nargs == 1) {
        sorted_ids(state, ids, &count);
        used += (size_t)snprintf(out + used, cap - used, "OK QUERY ALL n=%d", count);
        for (i = 0; i < count; i++) {
            Room *room = find_room(state, ids[i]);
            if (room == NULL) {
                continue;
            }
            format_room(room, line, sizeof(line));
            if (used + strlen(line) + 2 < cap) {
                used += (size_t)snprintf(out + used, cap - used, "\n%s", line);
            }
        }
        return;
    }
    if (strcmp(head, "STATS") == 0 && nargs == 1) {
        stats_line(state, out, cap);
        return;
    }
    if (strcmp(head, "TOP") == 0) {
        if (nargs != 2) {
            snprintf(out, cap, "ERR BAD_CMD");
            return;
        }
        if (!in_range(args[1], 1, 1000, &limit)) {
            snprintf(out, cap, "ERR BAD_ARG");
            return;
        }
        top_line(state, limit, out, cap);
        return;
    }
    if (nargs != 1) {
        snprintf(out, cap, "ERR BAD_CMD");
        return;
    }
    if (!valid_id(args[0])) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    Room *room = find_room(state, args[0]);
    if (room == NULL) {
        snprintf(out, cap, "ERR ROOM_NOT_FOUND");
        return;
    }
    format_room(room, out, cap);
}
