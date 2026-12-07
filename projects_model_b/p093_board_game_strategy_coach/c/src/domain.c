#include "common.h"

static int role_bonus(int role) {
    switch (role) {
        case 1: return 7;
        case 2: return 12;
        case 3: return 5;
        case 4: return 9;
        default: return -1;
    }
}

bool dom_make(const char *id, int role, int pos, int res, int goal, Player *out) {
    if (!lex_id(id) || role_bonus(role) < 0) return false;
    if (pos < 0 || pos > 23 || res < 0 || res > 1000 || goal < 0 || goal > 100) return false;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    out->role = role;
    out->pos = pos;
    out->res = res;
    out->goal = goal;
    return true;
}

int64_t dom_score(const Player *player, int64_t target) {
    int64_t raw = (int64_t)player->pos * 11 + (int64_t)player->res * 2;
    raw += (int64_t)player->goal * 37 + role_bonus(player->role);
    if (player->goal >= target) raw += 100;
    return raw > 9999 ? 9999 : raw;
}

const char *dom_status(const Player *player, int64_t target) {
    if (player->goal >= target) return "WINNING";
    if (player->pos >= 18 && player->res >= 250) return "PRESSURE";
    if (player->pos >= 12) return "MIDGAME";
    return "OPENING";
}

Advice dom_advise(const Player *player, int64_t target) {
    Advice advice;
    if (player->goal >= target) {
        strcpy(advice.action, "HOLD");
        strcpy(advice.reason, "GOAL_MET");
    } else if (player->res >= 250) {
        strcpy(advice.action, "BUILD");
        strcpy(advice.reason, "RESERVE_READY");
    } else if (player->pos % 3 == 0) {
        strcpy(advice.action, "SCOUT");
        strcpy(advice.reason, "SCOUT_ROUTE");
    } else {
        strcpy(advice.action, "ADVANCE");
        strcpy(advice.reason, "ADVANCE_LINE");
    }
    return advice;
}

void dom_changed(const Player *player, int pos, int res, int goal, Player *out) {
    *out = *player;
    out->pos = pos;
    out->res = res;
    out->goal = goal;
}
