#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 absolute_value(i64 value) {
    return value < 0 ? -value : value;
}

}  // namespace

World engine::make_world() {
    World world;
    world.rows = 5;
    world.cols = 5;
    world.budget = 100;
    world.limit = 10;
    world.goal_r = 0;
    world.goal_c = 0;
    world.energy = 100;
    world.tick = 0;
    world.claimed_by.clear();
    world.claimed_team.clear();
    world.ready = false;
    return world;
}

bool engine::in_bounds(const World& world, i64 r, i64 c) {
    return r >= 0 && r < world.rows && c >= 0 && c < world.cols;
}

i64 engine::unit_score(const Unit& unit, const World& world) {
    const i64 distance = absolute_value(unit.r - world.goal_r) +
                         absolute_value(unit.c - world.goal_c);
    const i64 raw = unit.power * 100 + (unit.claimed != 0 ? 1000 : 0) - distance * 5;
    return raw > 0 ? raw : 0;
}

Status engine::dom_validate_unit(const Unit& unit) {
    if (unit.team != "RED" && unit.team != "BLUE") {
        return Status::BadArg;
    }
    if (unit.r < 0 || unit.c < 0 || unit.power < 0 || unit.power > 10000 ||
        unit.cost < 0 || unit.cost > 1000) {
        return Status::BadArg;
    }
    return Status::Ok;
}
