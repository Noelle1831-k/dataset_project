#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static const vector<string> FILTER_KEYS = {"row", "col", "state", "minfit", "sort", "order", "limit"};
static const vector<string> STATES = {"placed", "idle", "any"};
static const vector<string> SORT_FIELDS = {"fit", "id", "slot", "rot"};
static const vector<string> ORDERS = {"asc", "desc"};

Status parseFilterSpec(const Command &cmd, FilterSpec &spec) {
    if (strayKey(cmd, FILTER_KEYS)) {
        return Status::BadArg;
    }
    if (cmd.has("row")) {
        if (argInt(cmd, "row", 0, 49, spec.row) != Status::Ok) {
            return Status::BadArg;
        }
        spec.hasRow = true;
    }
    if (cmd.has("col")) {
        if (argInt(cmd, "col", 0, 49, spec.col) != Status::Ok) {
            return Status::BadArg;
        }
        spec.hasCol = true;
    }
    Status status = argChoiceDefault(cmd, "state", STATES, "any", spec.state);
    if (status != Status::Ok) {
        return status;
    }
    if (cmd.has("minfit")) {
        if (argInt(cmd, "minfit", 0, 100, spec.minfit) != Status::Ok) {
            return Status::BadArg;
        }
        spec.hasMinfit = true;
    }
    status = argChoiceDefault(cmd, "sort", SORT_FIELDS, "fit", spec.sort);
    if (status != Status::Ok) {
        return status;
    }
    string chosenOrder;
    status = argChoiceDefault(cmd, "order", ORDERS, "", chosenOrder);
    if (status != Status::Ok) {
        return status;
    }
    if (!chosenOrder.empty()) {
        spec.order = chosenOrder;
    } else {
        spec.order = (spec.sort == "fit" || spec.sort == "rot") ? "desc" : "asc";
    }
    status = argIntDefault(cmd, "limit", 0, 9999, 0, spec.limit);
    return status;
}

static bool matches(const Piece &piece, const FilterSpec &spec) {
    if (spec.hasRow && piece.row != spec.row) {
        return false;
    }
    if (spec.hasCol && piece.col != spec.col) {
        return false;
    }
    if (spec.state != "any" && piece.state() != spec.state) {
        return false;
    }
    if (spec.hasMinfit && piece.fit < spec.minfit) {
        return false;
    }
    return true;
}

static bool comesBefore(Piece *left, Piece *right, const FilterSpec &spec) {
    const bool descending = spec.order == "desc";
    if (spec.sort == "slot") {
        if (left->row != right->row) {
            return descending ? left->row > right->row : left->row < right->row;
        }
        if (left->col != right->col) {
            return descending ? left->col > right->col : left->col < right->col;
        }
    } else {
        i64 a = left->id;
        i64 b = right->id;
        if (spec.sort == "fit") {
            a = left->fit;
            b = right->fit;
        } else if (spec.sort == "rot") {
            a = left->rot;
            b = right->rot;
        }
        if (a != b) {
            return descending ? a > b : a < b;
        }
    }
    return left->id < right->id;
}

vector<Piece *> filterPieces(Registry &repo, const FilterSpec &spec) {
    vector<Piece *> results;
    for (Piece *piece : repo.pieces()) {
        if (matches(*piece, spec)) {
            results.push_back(piece);
        }
    }
    sort(results.begin(), results.end(), [&spec](Piece *left, Piece *right) {
        return comesBefore(left, right, spec);
    });
    if (spec.limit > 0 && static_cast<i64>(results.size()) > spec.limit) {
        results.resize(static_cast<size_t>(spec.limit));
    }
    return results;
}

} // namespace engine
