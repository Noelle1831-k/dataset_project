#include "app.h"

static void set_error(char *out, const char *code) {
    snprintf(out, REPLY_MAX, "%s", code);
}

WindowCheck window_from(char tokens[][TOKEN_MAX], int at) {
    WindowCheck check;
    check.ok = false;
    check.start = 0;
    check.end = 0;
    check.error = "ERR BAD_ARG";
    int start = 0;
    int end = 0;
    bool start_ok = parse_int(tokens[at], &start);
    bool end_ok = parse_int(tokens[at + 1], &end);
    if (!start_ok || !end_ok
        || !in_range(start, 0, CLOCK_MAX - 1)
        || !in_range(end, 1, CLOCK_MAX)) {
        return check;
    }
    if (start >= end) {
        check.error = "ERR BAD_WINDOW";
        return check;
    }
    check.ok = true;
    check.start = start;
    check.end = end;
    check.error = "";
    return check;
}

void apply_add(Store *store, History *history, char tokens[][TOKEN_MAX],
               int count, char *out) {
    if (count != 6) {
        set_error(out, "ERR BAD_ARG");
        return;
    }
    const char *pid = tokens[1];
    if (!valid_id(pid)) {
        set_error(out, "ERR BAD_ID");
        return;
    }
    char sport[SPORT_MAX_LEN + 1];
    normalize_sport(tokens[2], sport);
    if (!valid_sport(sport)) {
        set_error(out, "ERR BAD_SPORT");
        return;
    }
    int skill = 0;
    if (!parse_int(tokens[3], &skill)
        || !in_range(skill, SKILL_LOW, SKILL_HIGH)) {
        set_error(out, "ERR BAD_ARG");
        return;
    }
    WindowCheck check = window_from(tokens, 4);
    if (!check.ok) {
        set_error(out, check.error);
        return;
    }
    if (store_find(store, pid) != NULL) {
        set_error(out, "ERR DUP_ID");
        return;
    }
    Player *player = store_add_player(store, pid, sport, skill,
                                      check.start, check.end);
    if (player == NULL) {
        set_error(out, "ERR CAPACITY");
        return;
    }
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_ADD;
    strcpy(entry.pid, pid);
    history_push(history, &entry);
    snprintf(out, REPLY_MAX, "OK ADDED %s", pid);
}

void apply_update(Store *store, History *history, char tokens[][TOKEN_MAX],
                  int count, char *out) {
    if (count < 4) {
        set_error(out, "ERR BAD_ARG");
        return;
    }
    const char *pid = tokens[1];
    Player *player = store_find(store, pid);
    if (player == NULL) {
        set_error(out, valid_id(pid) ? "ERR NO_ID" : "ERR BAD_ID");
        return;
    }
    char field[TOKEN_MAX];
    copy_lower(tokens[2], field);
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_UPDATE;
    strcpy(entry.pid, pid);
    if (strcmp(field, "skill") == 0) {
        if (count != 4) {
            set_error(out, "ERR BAD_ARG");
            return;
        }
        int value = 0;
        if (!parse_int(tokens[3], &value)
            || !in_range(value, SKILL_LOW, SKILL_HIGH)) {
            set_error(out, "ERR BAD_ARG");
            return;
        }
        entry.field = FIELD_SKILL;
        entry.old_int = player->skill;
        player->skill = value;
    } else if (strcmp(field, "sport") == 0) {
        if (count != 4) {
            set_error(out, "ERR BAD_ARG");
            return;
        }
        char sport[SPORT_MAX_LEN + 1];
        normalize_sport(tokens[3], sport);
        if (!valid_sport(sport)) {
            set_error(out, "ERR BAD_SPORT");
            return;
        }
        entry.field = FIELD_SPORT;
        strcpy(entry.old_str, player->sport);
        strcpy(player->sport, sport);
    } else if (strcmp(field, "window") == 0) {
        if (count != 5) {
            set_error(out, "ERR BAD_ARG");
            return;
        }
        WindowCheck check = window_from(tokens, 3);
        if (!check.ok) {
            set_error(out, check.error);
            return;
        }
        entry.field = FIELD_WINDOW;
        entry.old_start = player->start;
        entry.old_end = player->end;
        player->start = check.start;
        player->end = check.end;
    } else {
        set_error(out, "ERR BAD_FIELD");
        return;
    }
    history_push(history, &entry);
    snprintf(out, REPLY_MAX, "OK UPDATED %s %s", pid, field);
}

void apply_delete(Store *store, History *history, char tokens[][TOKEN_MAX],
                  int count, char *out) {
    if (count != 2) {
        set_error(out, "ERR BAD_ARG");
        return;
    }
    const char *pid = tokens[1];
    if (!valid_id(pid)) {
        set_error(out, "ERR BAD_ID");
        return;
    }
    Player *player = store_find(store, pid);
    if (player == NULL) {
        set_error(out, "ERR NO_ID");
        return;
    }
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_DEL;
    strcpy(entry.pid, pid);
    strcpy(entry.old_str, player->sport);
    entry.old_int = player->skill;
    entry.old_start = player->start;
    entry.old_end = player->end;
    history_push(history, &entry);
    int cancelled = store_remove_player(store, pid);
    snprintf(out, REPLY_MAX, "OK DELETED %s %d", pid, cancelled);
}

void apply_book(Store *store, History *history, char tokens[][TOKEN_MAX],
                int count, char *out) {
    if (count != 5) {
        set_error(out, "ERR BAD_ARG");
        return;
    }
    const char *first = tokens[1];
    const char *second = tokens[2];
    if (!valid_id(first) || !valid_id(second)) {
        set_error(out, "ERR BAD_ID");
        return;
    }
    if (strcmp(first, second) == 0) {
        set_error(out, "ERR SAME_ID");
        return;
    }
    WindowCheck check = window_from(tokens, 3);
    if (!check.ok) {
        set_error(out, check.error);
        return;
    }
    Player *player_a = store_find(store, first);
    if (player_a == NULL) {
        set_error(out, "ERR NO_ID");
        return;
    }
    Player *player_b = store_find(store, second);
    if (player_b == NULL) {
        set_error(out, "ERR NO_ID");
        return;
    }
    if (strcmp(player_a->sport, player_b->sport) != 0) {
        set_error(out, "ERR SPORT_MISMATCH");
        return;
    }
    if (player_a->start > check.start || check.end > player_a->end
        || player_b->start > check.start || check.end > player_b->end) {
        set_error(out, "ERR AVAILABILITY");
        return;
    }
    for (int i = 0; i < MAX_SESSIONS; i++) {
        Session *session = &store->sessions[i];
        if (!session->used) {
            continue;
        }
        bool touches = strcmp(session->first, first) == 0
            || strcmp(session->second, first) == 0
            || strcmp(session->first, second) == 0
            || strcmp(session->second, second) == 0;
        if (!touches) {
            continue;
        }
        int left = session->start > check.start ? session->start : check.start;
        int right = session->end < check.end ? session->end : check.end;
        if (left < right) {
            set_error(out, "ERR CONFLICT");
            return;
        }
    }
    int sid = store_add_session(store, first, second, check.start, check.end);
    if (sid < 0) {
        set_error(out, "ERR CAPACITY");
        return;
    }
    player_a->games += 1;
    player_b->games += 1;
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_BOOK;
    entry.sid = sid;
    strcpy(entry.pid, first);
    strcpy(entry.other, second);
    history_push(history, &entry);
    snprintf(out, REPLY_MAX, "OK BOOKED %d", sid);
}
