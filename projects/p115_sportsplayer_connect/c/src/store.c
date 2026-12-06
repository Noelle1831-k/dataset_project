#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->next_sid = 1;
}

Player *store_find(Store *store, const char *pid) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (store->players[i].used && strcmp(store->players[i].pid, pid) == 0) {
            return &store->players[i];
        }
    }
    return NULL;
}

int store_player_count(const Store *store) {
    int count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (store->players[i].used) {
            count++;
        }
    }
    return count;
}

int store_open_slot(const Store *store) {
    if (store_player_count(store) >= MAX_PLAYERS) {
        return -1;
    }
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (!store->players[i].used) {
            return i;
        }
    }
    return -1;
}

Player *store_add_player(Store *store, const char *pid, const char *sport,
                         int skill, int start, int end) {
    int slot = store_open_slot(store);
    if (slot < 0) {
        return NULL;
    }
    Player *player = &store->players[slot];
    strcpy(player->pid, pid);
    strcpy(player->sport, sport);
    player->skill = skill;
    player->start = start;
    player->end = end;
    player->games = 0;
    player->used = 1;
    return player;
}

static bool session_touches(const Session *session, const char *pid) {
    return strcmp(session->first, pid) == 0
        || strcmp(session->second, pid) == 0;
}

int store_remove_player(Store *store, const char *pid) {
    Player *player = store_find(store, pid);
    if (player == NULL) {
        return -1;
    }
    player->used = 0;
    int cancelled = 0;
    for (int i = 0; i < MAX_SESSIONS; i++) {
        Session *session = &store->sessions[i];
        if (!session->used || !session_touches(session, pid)) {
            continue;
        }
        const char *other = strcmp(session->first, pid) == 0
            ? session->second : session->first;
        Player *partner = store_find(store, other);
        if (partner != NULL && partner->games > 0) {
            partner->games -= 1;
        }
        session->used = 0;
        cancelled += 1;
    }
    return cancelled;
}

int store_add_session(Store *store, const char *first, const char *second,
                      int start, int end) {
    if (store_session_count(store) >= MAX_SESSIONS) {
        return -1;
    }
    int slot = -1;
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (!store->sessions[i].used) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return -1;
    }
    Session *session = &store->sessions[slot];
    session->sid = store->next_sid;
    strcpy(session->first, first);
    strcpy(session->second, second);
    session->start = start;
    session->end = end;
    session->used = 1;
    store->next_sid += 1;
    return session->sid;
}

int store_remove_session(Store *store, int sid) {
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (store->sessions[i].used && store->sessions[i].sid == sid) {
            store->sessions[i].used = 0;
            return 1;
        }
    }
    return 0;
}

int store_session_count(const Store *store) {
    int count = 0;
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (store->sessions[i].used) {
            count++;
        }
    }
    return count;
}

int store_session_minutes(const Store *store) {
    int minutes = 0;
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (store->sessions[i].used) {
            minutes += store->sessions[i].end - store->sessions[i].start;
        }
    }
    return minutes;
}
