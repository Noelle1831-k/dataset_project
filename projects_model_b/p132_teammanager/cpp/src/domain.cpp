#include "common.hpp"

using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::Duplicate: return "DUP_ID";
        case Status::WageCap: return "WAGE_CAP";
        case Status::Budget: return "BUDGET";
        case Status::Empty: return "EMPTY";
        case Status::NotFound: return "NOT_FOUND";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::NoInit: return "NO_INIT";
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN_CMD";
        case Status::Ok: break;
    }
    return "OK";
}

GameState engine::clone_state(const GameState &state) {
    GameState copy;
    copy.initialized = state.initialized;
    copy.budget = state.budget;
    copy.wageCap = state.wageCap;
    copy.players = state.players;
    copy.tick = state.tick;
    copy.points = state.points;
    copy.wins = state.wins;
    copy.draws = state.draws;
    copy.losses = state.losses;
    return copy;
}

bool engine::in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

Player engine::make_player(const string &id, const string &role, i64 rating,
                           i64 wage, i64 form) {
    Player player;
    player.id = id;
    player.role = role;
    player.rating = rating;
    player.wage = wage;
    player.form = form;
    player.trainings = 0;
    return player;
}

MatchOutcome engine::match_outcome(i64 margin) {
    if (margin >= 8) {
        return {"WIN", 3000, 3};
    }
    if (margin >= -8) {
        return {"DRAW", 1000, 1};
    }
    return {"LOSS", 0, 0};
}

