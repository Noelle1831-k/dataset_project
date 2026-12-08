#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::handle(const Parsed &parsed, vector<string> &lines) {
    if (parsed.command == "INIT") {
        return init(parsed, lines);
    }
    if (parsed.command == "DEPLOY") {
        return deploy(parsed, lines);
    }
    if (parsed.command == "MOVE") {
        return move(parsed, lines);
    }
    if (parsed.command == "STRIKE") {
        return strike(parsed, lines);
    }
    if (parsed.command == "ROLLBACK") {
        return rollback(parsed, lines);
    }
    return Status::Syntax;
}

Status OperationEngine::init(const Parsed &parsed, vector<string> &lines) {
    if (!parsed.only({"width", "height"})) {
        return Status::Syntax;
    }
    int width = 0;
    int height = 0;
    if (parsed.integer("width", width, true, 0, 1, 200) != Status::Ok ||
        parsed.integer("height", height, true, 0, 1, 200) != Status::Ok) {
        return Status::BadArg;
    }
    if (registry_.initialized) {
        return Status::State;
    }
    registry_.initialize(width, height);
    journal_.reset();
    ostringstream out;
    out << "OK INIT width=" << width << " height=" << height;
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::deploy(const Parsed &parsed, vector<string> &lines) {
    if (!parsed.only({"id", "side", "kind", "x", "y", "hp", "atk", "range"})) {
        return Status::Syntax;
    }
    if (!registry_.initialized) {
        return Status::State;
    }
    Unit unit;
    Status status = dom_build_unit(parsed, unit);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.get(unit.id) != nullptr) {
        return Status::Dup;
    }
    if (registry_.full()) {
        return Status::Full;
    }
    if (unit.x < 0 || unit.x >= registry_.width ||
        unit.y < 0 || unit.y >= registry_.height) {
        return Status::Bounds;
    }
    if (!registry_.occupant_at(unit.x, unit.y).empty()) {
        return Status::Occupied;
    }
    journal_.record(registry_);
    registry_.add(unit);
    lines.push_back("OK DEPLOY id=" + unit.id);
    return Status::Ok;
}

Status OperationEngine::move(const Parsed &parsed, vector<string> &lines) {
    if (!parsed.only({"id", "x", "y"})) {
        return Status::Syntax;
    }
    if (!registry_.initialized) {
        return Status::State;
    }
    if (!parsed.has("id")) {
        return Status::Syntax;
    }
    Unit *unit = registry_.get(parsed.get("id"));
    if (unit == nullptr) {
        return Status::NotFound;
    }
    int x = 0;
    int y = 0;
    if (parsed.integer("x", x, true, 0, -100000, 100000) != Status::Ok ||
        parsed.integer("y", y, true, 0, -100000, 100000) != Status::Ok) {
        return Status::BadArg;
    }
    if (!unit->active()) {
        return Status::BadArg;
    }
    if (x < 0 || x >= registry_.width || y < 0 || y >= registry_.height) {
        return Status::Bounds;
    }
    if (dom_manhattan(unit->x, unit->y, x, y) > dom_move_limit(unit->kind)) {
        return Status::BadArg;
    }
    if (!registry_.occupant_at(x, y, unit->id).empty()) {
        return Status::Occupied;
    }
    journal_.record(registry_);
    unit->x = x;
    unit->y = y;
    ostringstream out;
    out << "OK MOVE id=" << unit->id << " x=" << x << " y=" << y;
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::strike(const Parsed &parsed, vector<string> &lines) {
    if (!parsed.only({"id", "target"})) {
        return Status::Syntax;
    }
    if (!registry_.initialized) {
        return Status::State;
    }
    if (!parsed.has("id") || !parsed.has("target")) {
        return Status::Syntax;
    }
    Unit *attacker = registry_.get(parsed.get("id"));
    Unit *target = registry_.get(parsed.get("target"));
    if (attacker == nullptr || target == nullptr) {
        return Status::NotFound;
    }
    if (!attacker->active() || !target->active() || attacker->side == target->side) {
        return Status::BadArg;
    }
    int distance = dom_manhattan(attacker->x, attacker->y, target->x, target->y);
    if (distance > attacker->range) {
        return Status::BadArg;
    }
    int damage = dom_damage(*attacker, distance);
    journal_.record(registry_);
    int applied = min(damage, target->hp);
    target->hp -= applied;
    int side = registry_.side_index(attacker->side);
    SideTotal &totals = registry_.totals[static_cast<size_t>(side)];
    totals.damage += applied;
    totals.score += applied;
    if (target->hp == 0) {
        target->status = "dead";
        totals.kills += 1;
        totals.score += 25;
    }
    ostringstream out;
    out << "OK STRIKE " << attacker->id << " " << target->id
        << " dmg=" << damage << " hp=" << target->hp
        << " status=" << target->status;
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::rollback(const Parsed &parsed, vector<string> &lines) {
    if (!parsed.only({"steps"})) {
        return Status::Syntax;
    }
    if (!registry_.initialized) {
        return Status::State;
    }
    int steps = 1;
    if (parsed.integer("steps", steps, false, 1, 1, 100) != Status::Ok) {
        return Status::BadArg;
    }
    if (!journal_.rollback(registry_, steps)) {
        return Status::Empty;
    }
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps;
    lines.push_back(out.str());
    return Status::Ok;
}
