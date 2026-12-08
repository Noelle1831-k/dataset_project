#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Ship &ship) {
    if (ships_.count(ship.ident) != 0) throw EngineError("DUPLICATE");
    if (static_cast<int>(ships_.size()) >= MAX_SHIPS) throw EngineError("LIMIT");
    ships_.insert(make_pair(ship.ident, ship));
}

Ship &Registry::lookup(const string &ident) {
    auto found = ships_.find(ident);
    if (found == ships_.end()) throw EngineError("NOT_FOUND");
    return found->second;
}

const Ship &Registry::lookup(const string &ident) const {
    auto found = ships_.find(ident);
    if (found == ships_.end()) throw EngineError("NOT_FOUND");
    return found->second;
}

i64 Registry::count() const {
    return static_cast<i64>(ships_.size());
}

vector<Ship> Registry::all_ships() const {
    vector<Ship> result;
    for (const auto &entry : ships_) result.push_back(entry.second);
    return result;
}

StatusCounts Registry::counts() const {
    StatusCounts result;
    for (const auto &entry : ships_) {
        const Ship &ship = entry.second;
        if (ship.status == Status::Ready) result.ready += 1;
        else if (ship.status == Status::Deployed) result.deployed += 1;
        else result.destroyed += 1;
        if (ship.status != Status::Destroyed && ship.hull < ship.max_hull) result.damaged += 1;
    }
    return result;
}

vector<Ship> Registry::export_ships() const {
    return all_ships();
}

void Registry::import_snapshot(const vector<Ship> &rows) {
    ships_.clear();
    for (const Ship &ship : rows) ships_.insert(make_pair(ship.ident, ship));
}
