#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static i64 meanOf(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

static i64 medianOf(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    const size_t index = (values.size() - 1) / 2;
    return values[index];
}

static i64 percentileOf(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    i64 rank = (percent * static_cast<i64>(values.size()) + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= static_cast<i64>(values.size())) {
        rank = static_cast<i64>(values.size()) - 1;
    }
    return values[static_cast<size_t>(rank)];
}

Aggregate aggregatePieces(const vector<Piece *> &pieces, const Counters &counts) {
    vector<i64> values;
    for (const Piece *piece : pieces) {
        if (piece->placed) {
            values.push_back(piece->fit);
        }
    }
    sort(values.begin(), values.end());
    const i64 best = values.empty() ? 0 : values.back();
    i64 bestId = 0;
    for (const Piece *piece : pieces) {
        if (piece->placed && piece->fit == best) {
            bestId = piece->id;
            break;
        }
    }
    i64 perfect = 0;
    for (const Piece *piece : pieces) {
        if (piece->placed && piece->fit == 100) {
            perfect += 1;
        }
    }
    Aggregate agg;
    agg.pieces = counts.pieces;
    agg.placed = counts.placed;
    agg.idle = counts.idle;
    agg.mean = meanOf(values);
    agg.median = medianOf(values);
    agg.p90 = percentileOf(values, 90);
    agg.best = best;
    agg.bestId = bestId;
    agg.perfect = perfect;
    return agg;
}

string renderRegister(const OperationResult &result) {
    return "OK REGISTER id=" + to_string(result.id) + " slot=" + to_string(result.row) + "," + to_string(result.col);
}

string renderStatus(const OperationResult &result) {
    return "OK " + result.kind + " id=" + to_string(result.id) + " rot=" + to_string(result.rot) +
           " fit=" + to_string(result.fit) + " grade=" + to_string(result.grade);
}

string renderRemove(const OperationResult &result) {
    return "OK REMOVE id=" + to_string(result.id);
}

string renderRollback(const OperationResult &result) {
    return "OK ROLLBACK applied=" + to_string(result.applied) + " remaining=" + to_string(result.remaining);
}

vector<string> renderFilter(const vector<Piece *> &pieces) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(pieces.size()));
    for (const Piece *piece : pieces) {
        lines.push_back("PIECE id=" + to_string(piece->id) + " slot=" + to_string(piece->row) + "," +
                        to_string(piece->col) + " rot=" + to_string(piece->rot) + " state=" + piece->state() +
                        " fit=" + to_string(piece->fit));
    }
    lines.push_back("END");
    return lines;
}

string renderReport(const Aggregate &agg) {
    return "REPORT pieces=" + to_string(agg.pieces) + " placed=" + to_string(agg.placed) +
           " idle=" + to_string(agg.idle) + " mean=" + to_string(agg.mean) +
           " median=" + to_string(agg.median) + " p90=" + to_string(agg.p90) +
           " best=" + to_string(agg.best) + " best_id=" + to_string(agg.bestId) +
           " perfect=" + to_string(agg.perfect);
}

string renderError(Status status) {
    return "ERR " + errorToken(status);
}

} // namespace engine
