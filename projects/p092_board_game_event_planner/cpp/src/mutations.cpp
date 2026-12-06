#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

Outcome cmd_event(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 6)) {
        return make_err("BAD_ARGS");
    }
    const std::string &eid = tokens[1];
    const std::string &title = tokens[2];
    bool date_ok = false;
    int date = parse_int(tokens[3], 20000101, 21001231, date_ok);
    bool cap_ok = false;
    int cap = parse_int(tokens[4], 1, 500, cap_ok);
    bool min_ok = false;
    int minutes = parse_int(tokens[5], 30, 1440, min_ok);
    if (!is_name(eid) || !is_name(title)) {
        return make_err("BAD_ARGS");
    }
    if (!date_ok || !date_parts_ok(date) || !cap_ok || !min_ok) {
        return make_err("BAD_ARGS");
    }
    if (find_event(state, eid) != 0) {
        return make_err("DUP_ID");
    }
    if (static_cast<int>(state.events.size()) >= MAX_EVENTS) {
        return make_err("BAD_ARGS");
    }
    Event event;
    event.id = eid;
    event.title = title;
    event.date = date;
    event.capacity = cap;
    event.minutes = minutes;
    state.events[eid] = event;
    return make_ok({"OK EVENT " + eid});
}

Outcome cmd_player(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 4)) {
        return make_err("BAD_ARGS");
    }
    const std::string &pid = tokens[1];
    const std::string &name = tokens[2];
    bool tier_ok = false;
    int tier = parse_int(tokens[3], 1, 5, tier_ok);
    if (!is_name(pid) || !is_name(name) || !tier_ok) {
        return make_err("BAD_ARGS");
    }
    if (find_player(state, pid) != 0) {
        return make_err("DUP_ID");
    }
    if (static_cast<int>(state.players.size()) >= MAX_PLAYERS) {
        return make_err("BAD_ARGS");
    }
    Player player;
    player.id = pid;
    player.name = name;
    player.tier = tier;
    state.players[pid] = player;
    return make_ok({"OK PLAYER " + pid});
}

Outcome cmd_game(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 7)) {
        return make_err("BAD_ARGS");
    }
    const std::string &gid = tokens[1];
    const std::string &title = tokens[2];
    bool min_ok = false;
    int minp = parse_int(tokens[3], 1, 8, min_ok);
    if (!min_ok) {
        return make_err("BAD_ARGS");
    }
    bool max_ok = false;
    int maxp = parse_int(tokens[4], minp, 12, max_ok);
    bool min_ok2 = false;
    int minutes = parse_int(tokens[5], 10, 600, min_ok2);
    bool cx_ok = false;
    int complexity = parse_int(tokens[6], 1, 10, cx_ok);
    if (!is_name(gid) || !is_name(title) || !max_ok || !min_ok2 || !cx_ok) {
        return make_err("BAD_ARGS");
    }
    if (find_game(state, gid) != 0) {
        return make_err("DUP_ID");
    }
    if (static_cast<int>(state.games.size()) >= MAX_GAMES) {
        return make_err("BAD_ARGS");
    }
    Game game;
    game.id = gid;
    game.title = title;
    game.minp = minp;
    game.maxp = maxp;
    game.minutes = minutes;
    game.complexity = complexity;
    state.games[gid] = game;
    return make_ok({"OK GAME " + gid});
}

Outcome cmd_join(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3 && tokens.size() != 4) {
        return make_err("BAD_ARGS");
    }
    const std::string &eid = tokens[1];
    const std::string &pid = tokens[2];
    int pref = 0;
    if (tokens.size() == 4) {
        bool pref_ok = false;
        pref = parse_int(tokens[3], 0, 2, pref_ok);
        if (!pref_ok) {
            return make_err("BAD_ARGS");
        }
    }
    Event *event = find_event(state, eid);
    if (event == 0) {
        return make_err("NO_EVENT");
    }
    if (find_player(state, pid) == 0) {
        return make_err("NO_PLAYER");
    }
    if (find_attendee(state, eid, pid) != 0) {
        return make_err("ALREADY_JOINED");
    }
    int party = party_size(state, eid);
    if (party >= event->capacity) {
        return make_err("EVENT_FULL");
    }
    if (static_cast<int>(state.attendees.size()) >= MAX_ATTENDEES) {
        return make_err("BAD_ARGS");
    }
    add_attendee(state, eid, pid, pref);
    return make_ok({"OK JOIN " + eid + " " + pid + " " + std::to_string(party + 1)});
}

Outcome cmd_leave(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 3)) {
        return make_err("BAD_ARGS");
    }
    const std::string &eid = tokens[1];
    const std::string &pid = tokens[2];
    if (find_event(state, eid) == 0) {
        return make_err("NO_EVENT");
    }
    if (find_attendee(state, eid, pid) == 0) {
        return make_err("NOT_ATTENDEE");
    }
    remove_attendee(state, eid, pid);
    int party = party_size(state, eid);
    return make_ok({"OK LEAVE " + eid + " " + pid + " " + std::to_string(party)});
}

Outcome cmd_assign(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 3)) {
        return make_err("BAD_ARGS");
    }
    const std::string &eid = tokens[1];
    const std::string &gid = tokens[2];
    Event *event = find_event(state, eid);
    if (event == 0) {
        return make_err("NO_EVENT");
    }
    Game *game = find_game(state, gid);
    if (game == 0) {
        return make_err("NO_GAME");
    }
    if (find_session(state, eid) != 0) {
        return make_err("SESSION_EXISTS");
    }
    if (static_cast<int>(state.sessions.size()) >= MAX_SESSIONS) {
        return make_err("BAD_ARGS");
    }
    int party = party_size(state, eid);
    if (party < game->minp || party > game->maxp) {
        return make_err("GAME_FIT");
    }
    if (game->minutes > event->minutes) {
        return make_err("GAME_FIT");
    }
    Session session;
    session.eid = eid;
    session.gid = gid;
    state.sessions[eid] = session;
    return make_ok({"OK ASSIGN " + eid + " " + gid});
}
