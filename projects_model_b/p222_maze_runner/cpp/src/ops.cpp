#include "common.hpp"

using namespace std;

namespace engine {

Result OperationEngine::handle_init(const KeyValues &kv) {
    const vector<string> allowed = {"level", "rows", "cols"};
    if (reject_unknown_keys(kv, allowed)) {
        return failure("BAD_ARG");
    }
    i64 level = DEFAULT_LEVEL;
    i64 rows = DEFAULT_SIZE;
    i64 cols = DEFAULT_SIZE;
    if (has_key(kv, "level") &&
        !parse_int(kv.at("level"), LEVEL_MIN, LEVEL_MAX, level)) {
        return failure("BAD_ARG");
    }
    if (has_key(kv, "rows") &&
        !parse_int(kv.at("rows"), MIN_SIZE, MAX_SIZE, rows)) {
        return failure("BAD_ARG");
    }
    if (has_key(kv, "cols") &&
        !parse_int(kv.at("cols"), MIN_SIZE, MAX_SIZE, cols)) {
        return failure("BAD_ARG");
    }
    if (validate_board(level, rows, cols) != Status::Ok) {
        return failure("BAD_ARG");
    }
    if (registry.ready && (registry.steps > 0 || registry.stars > 0)) {
        return failure("BAD_ARG");
    }
    registry.reset(static_cast<int>(level), static_cast<int>(rows),
                   static_cast<int>(cols));
    journal.clear();
    return success({"OK INIT level=" + to_string(level) + " rows=" +
                    to_string(rows) + " cols=" + to_string(cols) + " walls=" +
                    to_string(registry.wall_total) + " stars=" +
                    to_string(registry.star_total)});
}

Result OperationEngine::handle_move(const KeyValues &kv) {
    if (reject_unknown_keys(kv, {"d"})) {
        return failure("BAD_ARG");
    }
    if (!registry.ready) {
        return failure("NO_INIT");
    }
    if (registry.finished) {
        return failure("FINISHED");
    }
    if (!has_key(kv, "d")) {
        return failure("BAD_ARG");
    }
    string direction = kv.at("d");
    for (size_t i = 0; i < direction.size(); ++i) {
        direction[i] = static_cast<char>(
            toupper(static_cast<unsigned char>(direction[i])));
    }
    Delta delta;
    if (!direction_delta(direction, delta)) {
        return failure("BAD_ARG");
    }
    const int target_row = registry.row + delta.dr;
    const int target_col = registry.col + delta.dc;
    if (!in_bounds(registry.rows, registry.cols, target_row, target_col)) {
        return failure("BOUNDS");
    }
    if (registry.is_wall(target_row, target_col)) {
        return failure("WALL");
    }
    journal.record_move(registry.row, registry.col, registry.steps,
                        registry.finished);
    registry.row = target_row;
    registry.col = target_col;
    registry.steps += 1;
    registry.moves += 1;
    const pair<int, int> exit = exit_cell(registry.rows, registry.cols);
    if (target_row == exit.first && target_col == exit.second) {
        registry.finished = true;
    }
    const int star = registry.has_star(target_row, target_col) ? 1 : 0;
    return success({"OK MOVE at=" + to_string(target_row) + "," +
                    to_string(target_col) + " steps=" +
                    to_string(registry.steps) + " star=" + to_string(star)});
}

Result OperationEngine::handle_collect(const KeyValues &kv) {
    if (!kv.empty()) {
        return failure("BAD_ARG");
    }
    if (!registry.ready) {
        return failure("NO_INIT");
    }
    if (registry.finished) {
        return failure("FINISHED");
    }
    if (!registry.has_star(registry.row, registry.col)) {
        return failure("NO_STAR");
    }
    const i64 distance = manhattan(0, 0, registry.row, registry.col);
    journal.record_collect(registry.row, registry.col, registry.stars,
                           distance);
    registry.take_star(registry.row, registry.col);
    registry.stars += 1;
    registry.collects += 1;
    registry.collected_distances.push_back(distance);
    return success({"OK COLLECT stars=" + to_string(registry.stars) +
                    " total=" + to_string(registry.star_total)});
}

Result OperationEngine::handle_undo(const KeyValues &kv) {
    if (reject_unknown_keys(kv, {"n"})) {
        return failure("BAD_ARG");
    }
    if (!registry.ready) {
        return failure("NO_INIT");
    }
    i64 count = 0;
    if (!has_key(kv, "n") || !parse_int(kv.at("n"), 1, 2000, count)) {
        return failure("BAD_ARG");
    }
    if (count > static_cast<i64>(journal.size())) {
        return failure("UNDO_RANGE");
    }
    for (i64 i = 0; i < count; ++i) {
        Event entry;
        if (journal.pop_last(entry)) {
            replay(entry);
        }
    }
    registry.undos += 1;
    return success({"OK UNDO steps=" + to_string(registry.steps) +
                    " undone=" + to_string(count)});
}

void OperationEngine::replay(const Event &entry) {
    if (entry.kind == EventKind::Collect) {
        registry.stars = entry.stars;
        registry.collects -= 1;
        registry.put_star(entry.row, entry.col);
        if (!registry.collected_distances.empty()) {
            registry.collected_distances.pop_back();
        }
        return;
    }
    registry.row = entry.row;
    registry.col = entry.col;
    registry.steps = entry.steps;
    registry.finished = entry.finished;
    registry.moves -= 1;
}

}  // namespace engine
