#include "common.hpp"

using namespace std;

namespace engine {
namespace dom {

Kind kindOf(const string &text) {
    if (text == "road") return Kind::Road;
    if (text == "signal") return Kind::Signal;
    if (text == "transit") return Kind::Transit;
    throw EngineError("ARG");
}

Zone zoneOf(const string &text) {
    if (text == "north") return Zone::North;
    if (text == "south") return Zone::South;
    if (text == "east") return Zone::East;
    if (text == "west") return Zone::West;
    throw EngineError("ARG");
}

Mode modeOf(const string &text) {
    if (text == "balanced") return Mode::Balanced;
    if (text == "priority") return Mode::Priority;
    throw EngineError("ARG");
}

string kindName(Kind kind) {
    if (kind == Kind::Road) return "road";
    if (kind == Kind::Signal) return "signal";
    return "transit";
}

string zoneName(Zone zone) {
    if (zone == Zone::North) return "north";
    if (zone == Zone::South) return "south";
    if (zone == Zone::East) return "east";
    return "west";
}

string modeName(Mode mode) {
    return mode == Mode::Balanced ? "balanced" : "priority";
}

i64 utilization(const Asset &asset) {
    return (asset.flow * 10000) / asset.capacity;
}

Level levelOf(i64 util) {
    if (util <= 6000) return Level::Low;
    if (util <= 8500) return Level::Medium;
    if (util <= 10000) return Level::High;
    return Level::Critical;
}

string levelName(Level level) {
    if (level == Level::Low) return "LOW";
    if (level == Level::Medium) return "MEDIUM";
    if (level == Level::High) return "HIGH";
    return "CRITICAL";
}

i64 alertCutoff(Mode mode) {
    return mode == Mode::Balanced ? 8500 : 7000;
}

Asset build(const string &ident, Kind kind, Zone zone, i64 flow, i64 capacity) {
    if (flow < 0 || flow > 1000000 || capacity < 1 || capacity > 1000000) {
        throw EngineError("ARG");
    }
    return Asset{ident, kind, zone, flow, capacity};
}

void revise(Asset &asset, bool hasFlow, i64 flow, bool hasCapacity,
            i64 capacity, bool hasZone, Zone zone) {
    if (hasFlow && (flow < 0 || flow > 1000000)) throw EngineError("ARG");
    if (hasCapacity && (capacity < 1 || capacity > 1000000)) throw EngineError("ARG");
    if (hasFlow) asset.flow = flow;
    if (hasCapacity) asset.capacity = capacity;
    if (hasZone) asset.zone = zone;
}

}  // namespace dom
}  // namespace engine
