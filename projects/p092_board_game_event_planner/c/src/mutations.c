#include "app.h"

static int fail(const char *code) {
    printf("ERR %s\n", code);
    return 0;
}

int cmd_event(State *state, const Tokens *tokens) {
    if (tokens->argc != 6) {
        return fail("BAD_ARGS");
    }
    const char *eid = tokens->argv[1];
    const char *title = tokens->argv[2];
    int date = 0;
    int cap = 0;
    int minutes = 0;
    int date_ok = parse_int(tokens->argv[3], 20000101, 21001231, &date);
    int cap_ok = parse_int(tokens->argv[4], 1, 500, &cap);
    int min_ok = parse_int(tokens->argv[5], 30, 1440, &minutes);
    if (!is_name(eid) || !is_name(title)) {
        return fail("BAD_ARGS");
    }
    if (!date_ok || !date_parts_ok(date) || !cap_ok || !min_ok) {
        return fail("BAD_ARGS");
    }
    if (find_event(state, eid) >= 0) {
        return fail("DUP_ID");
    }
    if (state->event_count >= MAX_EVENTS) {
        return fail("BAD_ARGS");
    }
    Event *event = &state->events[state->event_count];
    copy_text(event->id, ID_CAP, eid);
    copy_text(event->title, ID_CAP, title);
    event->date = date;
    event->capacity = cap;
    event->minutes = minutes;
    state->event_count += 1;
    printf("OK EVENT %s\n", eid);
    return 1;
}

int cmd_player(State *state, const Tokens *tokens) {
    if (tokens->argc != 4) {
        return fail("BAD_ARGS");
    }
    const char *pid = tokens->argv[1];
    const char *name = tokens->argv[2];
    int tier = 1;
    if (!is_name(pid) || !is_name(name)) {
        return fail("BAD_ARGS");
    }
    if (!parse_int(tokens->argv[3], 1, 5, &tier)) {
        return fail("BAD_ARGS");
    }
    if (find_player(state, pid) >= 0) {
        return fail("DUP_ID");
    }
    if (state->player_count >= MAX_PLAYERS) {
        return fail("BAD_ARGS");
    }
    Player *player = &state->players[state->player_count];
    copy_text(player->id, ID_CAP, pid);
    copy_text(player->name, ID_CAP, name);
    player->tier = tier;
    state->player_count += 1;
    printf("OK PLAYER %s\n", pid);
    return 1;
}

int cmd_game(State *state, const Tokens *tokens) {
    if (tokens->argc != 7) {
        return fail("BAD_ARGS");
    }
    const char *gid = tokens->argv[1];
    const char *title = tokens->argv[2];
    int minp = 1;
    int maxp = 1;
    int minutes = 10;
    int complexity = 1;
    if (!parse_int(tokens->argv[3], 1, 8, &minp)) {
        return fail("BAD_ARGS");
    }
    int max_ok = parse_int(tokens->argv[4], minp, 12, &maxp);
    int min_ok = parse_int(tokens->argv[5], 10, 600, &minutes);
    int cx_ok = parse_int(tokens->argv[6], 1, 10, &complexity);
    if (!is_name(gid) || !is_name(title) || !max_ok || !min_ok || !cx_ok) {
        return fail("BAD_ARGS");
    }
    if (find_game(state, gid) >= 0) {
        return fail("DUP_ID");
    }
    if (state->game_count >= MAX_GAMES) {
        return fail("BAD_ARGS");
    }
    Game *game = &state->games[state->game_count];
    copy_text(game->id, ID_CAP, gid);
    copy_text(game->title, ID_CAP, title);
    game->minp = minp;
    game->maxp = maxp;
    game->minutes = minutes;
    game->complexity = complexity;
    state->game_count += 1;
    printf("OK GAME %s\n", gid);
    return 1;
}

int cmd_join(State *state, const Tokens *tokens) {
    if (tokens->argc != 3 && tokens->argc != 4) {
        return fail("BAD_ARGS");
    }
    const char *eid = tokens->argv[1];
    const char *pid = tokens->argv[2];
    int pref = 0;
    if (tokens->argc == 4) {
        if (!parse_int(tokens->argv[3], 0, 2, &pref)) {
            return fail("BAD_ARGS");
        }
    }
    int ev = find_event(state, eid);
    if (ev < 0) {
        return fail("NO_EVENT");
    }
    if (find_player(state, pid) < 0) {
        return fail("NO_PLAYER");
    }
    if (find_attendee(state, eid, pid) >= 0) {
        return fail("ALREADY_JOINED");
    }
    int party = party_size(state, eid);
    if (party >= state->events[ev].capacity) {
        return fail("EVENT_FULL");
    }
    if (state->attendee_count >= MAX_ATTENDEES) {
        return fail("BAD_ARGS");
    }
    add_attendee(state, eid, pid, pref);
    printf("OK JOIN %s %s %d\n", eid, pid, party + 1);
    return 1;
}

int cmd_leave(State *state, const Tokens *tokens) {
    if (tokens->argc != 3) {
        return fail("BAD_ARGS");
    }
    const char *eid = tokens->argv[1];
    const char *pid = tokens->argv[2];
    if (find_event(state, eid) < 0) {
        return fail("NO_EVENT");
    }
    if (find_attendee(state, eid, pid) < 0) {
        return fail("NOT_ATTENDEE");
    }
    remove_attendee(state, eid, pid);
    printf("OK LEAVE %s %s %d\n", eid, pid, party_size(state, eid));
    return 1;
}

int cmd_assign(State *state, const Tokens *tokens) {
    if (tokens->argc != 3) {
        return fail("BAD_ARGS");
    }
    const char *eid = tokens->argv[1];
    const char *gid = tokens->argv[2];
    int ev = find_event(state, eid);
    if (ev < 0) {
        return fail("NO_EVENT");
    }
    int gm = find_game(state, gid);
    if (gm < 0) {
        return fail("NO_GAME");
    }
    if (find_session(state, eid) >= 0) {
        return fail("SESSION_EXISTS");
    }
    if (state->session_count >= MAX_SESSIONS) {
        return fail("BAD_ARGS");
    }
    int party = party_size(state, eid);
    if (party < state->games[gm].minp || party > state->games[gm].maxp) {
        return fail("GAME_FIT");
    }
    if (state->games[gm].minutes > state->events[ev].minutes) {
        return fail("GAME_FIT");
    }
    Session *session = &state->sessions[state->session_count];
    copy_text(session->eid, ID_CAP, eid);
    copy_text(session->gid, ID_CAP, gid);
    state->session_count += 1;
    printf("OK ASSIGN %s %s\n", eid, gid);
    return 1;
}
