#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

PlaceResult OperationEngine::place(const ParsedLine &line) {
    registry_.ensure_ready();
    allow_only(line, {"player", "tile", "row", "col"});
    require_keys(line, {"player", "tile", "row", "col"});
    const i64 player = decode_int(line, "player", true);
    const i64 row = decode_int(line, "row", true);
    const i64 col = decode_int(line, "col", true);
    in_range(player, 1, registry_.player_count);
    in_range(row, 0, registry_.rows - 1);
    in_range(col, 0, registry_.cols - 1);
    const string tile = normalize_tile(line.fields.at("tile"));
    if (player != registry_.turn) {
        throw CliError("TURN");
    }
    if (registry_.cell(static_cast<int>(row), static_cast<int>(col)) != nullptr) {
        throw CliError("OCCUPIED");
    }
    const vector<Placement> adjacent = registry_.adjacent(
        static_cast<int>(row), static_cast<int>(col));
    int horizontal = 1 + registry_.run_length(
        static_cast<int>(row), static_cast<int>(col), 0, -1, tile);
    horizontal += registry_.run_length(
        static_cast<int>(row), static_cast<int>(col), 0, 1, tile);
    int vertical = 1 + registry_.run_length(
        static_cast<int>(row), static_cast<int>(col), -1, 0, tile);
    vertical += registry_.run_length(
        static_cast<int>(row), static_cast<int>(col), 1, 0, tile);
    const i64 points = placement_points(tile, adjacent, horizontal, vertical);
    journal_.record(registry_, "PLACE", "player=" + to_string(player));
    Placement placement;
    placement.player = static_cast<int>(player);
    placement.tile = tile;
    placement.row = static_cast<int>(row);
    placement.col = static_cast<int>(col);
    placement.points = points;
    registry_.add_placement(placement);
    registry_.turn = static_cast<int>(player) % registry_.player_count + 1;
    PlaceResult result;
    result.placement = placement;
    result.score = registry_.player(static_cast<int>(player)).score;
    result.turn = registry_.turn;
    result.filled = registry_.filled();
    return result;
}

RemoveResult OperationEngine::remove(const ParsedLine &line) {
    registry_.ensure_ready();
    allow_only(line, {"row", "col"});
    require_keys(line, {"row", "col"});
    const i64 row = decode_int(line, "row", true);
    const i64 col = decode_int(line, "col", true);
    in_range(row, 0, registry_.rows - 1);
    in_range(col, 0, registry_.cols - 1);
    const Placement *existing = registry_.cell(
        static_cast<int>(row), static_cast<int>(col));
    if (existing == nullptr) {
        throw CliError("EMPTY");
    }
    journal_.record(registry_, "REMOVE", "row=" + to_string(row) + " col=" + to_string(col));
    const Placement removed = registry_.drop_placement(
        static_cast<int>(row), static_cast<int>(col));
    RemoveResult result;
    result.placement = removed;
    result.score = registry_.player(removed.player).score;
    result.filled = registry_.filled();
    return result;
}

RollbackResult OperationEngine::rollback(const ParsedLine &line) {
    registry_.ensure_ready();
    allow_only(line, {"steps"});
    const i64 steps = decode_int(line, "steps", true);
    if (steps < 0 || steps > journal_.count()) {
        throw CliError("RANGE");
    }
    const i64 done = journal_.rollback(registry_, steps);
    RollbackResult result;
    result.steps = done;
    result.entries = journal_.count();
    return result;
}
