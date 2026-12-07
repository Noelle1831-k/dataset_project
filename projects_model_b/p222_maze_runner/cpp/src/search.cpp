#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const i64 kDefaultLimit = 200;
const i64 kMaxLimit = 1000;

struct Candidate {
    vector<i64> key;
    int row;
    int col;
    i64 distance;
};

bool matches(const Registry &registry, const string &kind, int row, int col) {
    const CellKind cell = registry.grid.at(row, col);
    if (kind == "star") {
        return cell == CellKind::Star && registry.has_star(row, col);
    }
    if (kind == "wall") {
        return cell == CellKind::Wall;
    }
    return cell == CellKind::Open;
}

vector<i64> order_key(const string &mode, int row, int col,
                      i64 distance) {
    if (mode == "row") {
        return {static_cast<i64>(row), static_cast<i64>(col)};
    }
    if (mode == "col") {
        return {static_cast<i64>(col), static_cast<i64>(row)};
    }
    return {distance, static_cast<i64>(row), static_cast<i64>(col)};
}

}  // namespace

Result run_query(const Registry &registry, const KeyValues &kv) {
    if (!registry.ready) {
        return failure("NO_INIT");
    }
    if (reject_unknown_keys(kv, {"kind", "sort", "limit"})) {
        return failure("BAD_ARG");
    }
    string kind;
    if (!has_key(kv, "kind") ||
        !parse_choice(kv.at("kind"), KINDS, kind)) {
        return failure("BAD_ARG");
    }
    string mode = "dist";
    if (has_key(kv, "sort") && !parse_choice(kv.at("sort"), SORTS, mode)) {
        return failure("BAD_ARG");
    }
    i64 limit = kDefaultLimit;
    if (has_key(kv, "limit") &&
        !parse_int(kv.at("limit"), 0, kMaxLimit, limit)) {
        return failure("BAD_ARG");
    }
    vector<Candidate> cells;
    for (int row = 0; row < registry.rows; ++row) {
        for (int col = 0; col < registry.cols; ++col) {
            if (!matches(registry, kind, row, col)) {
                continue;
            }
            Candidate cell;
            const i64 distance =
                manhattan(registry.row, registry.col, row, col);
            cell.key = order_key(mode, row, col, distance);
            cell.row = row;
            cell.col = col;
            cell.distance = distance;
            cells.push_back(cell);
        }
    }
    sort(cells.begin(), cells.end(),
         [](const Candidate &left, const Candidate &right) {
             return left.key < right.key;
         });
    const size_t shown = min(static_cast<size_t>(std::max<i64>(limit, 0)),
                             cells.size());
    vector<string> lines;
    for (size_t i = 0; i < shown; ++i) {
        lines.push_back("CELL r=" + to_string(cells[i].row) + " c=" +
                        to_string(cells[i].col) + " kind=" + kind +
                        " dist=" + to_string(cells[i].distance));
    }
    lines.push_back("OK QUERY count=" + to_string(shown));
    return success(lines);
}

}  // namespace engine
