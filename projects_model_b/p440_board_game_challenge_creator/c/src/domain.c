#include "common.h"

const char *const BOARDS[] = {"ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE"};
const int BOARD_COUNT = 5;
const char *const KINDS[] = {"SURVIVE", "COLLECT", "CONQUER", "ESCORT", "DEFEND"};
const int KIND_COUNT = 5;

const char *status_text(StatusCode code) {
    switch (code) {
        case ST_OK:
            return "";
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_LIMIT:
            return "LIMIT";
        case ST_RANGE:
            return "RANGE";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_UNKNOWN:
            return "UNKNOWN_CMD";
    }
    return "ARG";
}

int64_t dom_targets(const Challenge *challenge) {
    int64_t total = 0;
    for (int i = 0; i < challenge->mission_count; ++i) {
        total += challenge->missions[i].target;
    }
    return total;
}

int dom_mission_count(const Challenge *challenge) {
    return challenge->mission_count;
}

StatusCode dom_set_config(Challenge *challenge, const char *key, int64_t number,
                          const char *text) {
    if (strcmp(key, "board") == 0) {
        snprintf(challenge->board, sizeof(challenge->board), "%s", text);
        return ST_OK;
    }
    if (strcmp(key, "players") == 0) {
        challenge->players = number;
        return ST_OK;
    }
    if (strcmp(key, "difficulty") == 0) {
        challenge->difficulty = number;
        return ST_OK;
    }
    if (strcmp(key, "resources") == 0) {
        challenge->resources = number;
        return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode dom_attach(Challenge *challenge, const char *name, const char *kind,
                      int64_t target) {
    if (challenge->mission_count >= MAX_MISSIONS) {
        return ST_LIMIT;
    }
    for (int i = 0; i < challenge->mission_count; ++i) {
        if (strcmp(challenge->missions[i].name, name) == 0) {
            return ST_DUPLICATE;
        }
    }
    Mission *mission = &challenge->missions[challenge->mission_count];
    snprintf(mission->name, sizeof(mission->name), "%s", name);
    snprintf(mission->kind, sizeof(mission->kind), "%s", kind);
    mission->target = target;
    challenge->mission_count += 1;
    return ST_OK;
}

bool dom_valid(const Challenge *challenge) {
    bool board_ok = false;
    for (int i = 0; i < BOARD_COUNT; ++i) {
        if (strcmp(BOARDS[i], challenge->board) == 0) {
            board_ok = true;
            break;
        }
    }
    if (!board_ok || challenge->players < 2 || challenge->players > 6) {
        return false;
    }
    if (challenge->difficulty < 1 || challenge->difficulty > 5) {
        return false;
    }
    if (challenge->resources < 0 || challenge->resources > 9999) {
        return false;
    }
    return challenge->mission_count <= MAX_MISSIONS;
}
