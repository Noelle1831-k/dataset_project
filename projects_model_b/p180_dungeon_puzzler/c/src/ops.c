#include "common.h"

void ops_room(GameState *game, Journal *journal, const Args *args, char *out, size_t cap) {
    if (!game->initialized) {
        snprintf(out, cap, "ERR STATE not_init");
        return;
    }
    if (reg_is_full(game)) {
        snprintf(out, cap, "ERR ROOM_LIMIT");
        return;
    }
    const char *rid = lex_arg_str(args, "id");
    if (reg_find(game, rid) != NULL) {
        snprintf(out, cap, "ERR DUP id=%s", rid);
        return;
    }
    const i64 tier = lex_arg_int(args, "tier", TIER_MIN);
    const i64 reward = lex_arg_int(args, "reward", REWARD_MIN);
    const i64 cost = lex_arg_int(args, "cost", COST_MIN);
    Room room;
    if (!dom_make_room(rid, tier, reward, cost, &room)) {
        snprintf(out, cap, "ERR ARG room");
        return;
    }
    jrn_record(journal, game);
    reg_add(game, &room);
    snprintf(out, cap, "OK ROOM id=%s tier=%" PRId64 " reward=%" PRId64 " cost=%" PRId64,
             rid, tier, reward, cost);
}

void ops_enter(GameState *game, Journal *journal, const Args *args, char *out, size_t cap) {
    if (!game->initialized) {
        snprintf(out, cap, "ERR STATE not_init");
        return;
    }
    const char *rid = lex_arg_str(args, "room");
    Room *room = reg_find(game, rid);
    if (room == NULL) {
        snprintf(out, cap, "ERR NO_ROOM id=%s", rid);
        return;
    }
    if (room->state != ROOM_LOCKED) {
        snprintf(out, cap, "ERR ROOM_STATE id=%s state=%s", rid, dom_state_name(room->state));
        return;
    }
    if (game->focus < room->cost) {
        snprintf(out, cap, "ERR FOCUS need=%" PRId64 " have=%" PRId64, room->cost, game->focus);
        return;
    }
    jrn_record(journal, game);
    game->focus -= room->cost;
    room->state = ROOM_OPEN;
    game->turns += 1;
    snprintf(out, cap, "OK ENTER id=%s focus=%" PRId64, rid, game->focus);
}

void ops_hint(GameState *game, Journal *journal, const Args *args, char *out, size_t cap) {
    if (!game->initialized) {
        snprintf(out, cap, "ERR STATE not_init");
        return;
    }
    const char *rid = lex_arg_str(args, "room");
    Room *room = reg_find(game, rid);
    if (room == NULL) {
        snprintf(out, cap, "ERR NO_ROOM id=%s", rid);
        return;
    }
    if (room->state != ROOM_OPEN) {
        snprintf(out, cap, "ERR ROOM_STATE id=%s state=%s", rid, dom_state_name(room->state));
        return;
    }
    if (room->hints >= HINT_MAX) {
        snprintf(out, cap, "ERR HINT_LIMIT id=%s", rid);
        return;
    }
    if (game->focus < HINT_COST) {
        snprintf(out, cap, "ERR FOCUS need=%d have=%" PRId64, HINT_COST, game->focus);
        return;
    }
    jrn_record(journal, game);
    room->hints += 1;
    game->focus -= HINT_COST;
    game->turns += 1;
    snprintf(out, cap, "OK HINT id=%s hints=%" PRId64 " focus=%" PRId64,
             rid, room->hints, game->focus);
}

void ops_solve(GameState *game, Journal *journal, const Args *args, char *out, size_t cap) {
    i64 solved = 0;
    i64 open_rooms = 0;
    i64 locked = 0;
    if (!game->initialized) {
        snprintf(out, cap, "ERR STATE not_init");
        return;
    }
    const char *rid = lex_arg_str(args, "room");
    Room *room = reg_find(game, rid);
    if (room == NULL) {
        snprintf(out, cap, "ERR NO_ROOM id=%s", rid);
        return;
    }
    if (room->state != ROOM_OPEN) {
        snprintf(out, cap, "ERR ROOM_STATE id=%s state=%s", rid, dom_state_name(room->state));
        return;
    }
    const i64 payout = dom_payout(room->reward, room->hints);
    jrn_record(journal, game);
    room->payout = payout;
    room->state = ROOM_SOLVED;
    game->score += payout;
    game->focus = dom_clamp(game->focus + 2, 0, game->focus_cap);
    game->hp = dom_clamp(game->hp + room->tier * 2, 0, game->maxhp);
    game->turns += 1;
    reg_counts(game, &solved, &open_rooms, &locked);
    snprintf(out, cap, "OK SOLVE id=%s payout=%" PRId64 " score=%" PRId64
             " solved=%" PRId64, rid, payout, game->score, solved);
}
