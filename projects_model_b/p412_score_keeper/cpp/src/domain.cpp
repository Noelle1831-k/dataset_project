#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::make_team(const string &team_id, Team &out) {
    if (!is_team_token(team_id)) {
        return false;
    }
    Team fresh;
    fresh.team = team_id;
    fresh.score = 0;
    fresh.ticks = 0;
    fresh.updates = 0;
    fresh.status = STATUS_ACTIVE;
    out = fresh;
    return true;
}

Status engine::apply_update(Team &team, i64 delta, i64 ticks) {
    if (delta < -MAX_DELTA || delta > MAX_DELTA) {
        return Status::Domain;
    }
    if (ticks < 0 || ticks > MAX_TICK_STEP) {
        return Status::Domain;
    }
    const i64 next_score = team.score + delta;
    const i64 next_ticks = team.ticks + ticks;
    if (next_score < 0 || next_score > MAX_SCORE) {
        return Status::Domain;
    }
    if (next_ticks < 0 || next_ticks > MAX_TICKS) {
        return Status::Domain;
    }
    team.score = next_score;
    team.ticks = next_ticks;
    team.updates += 1;
    return Status::Ok;
}
