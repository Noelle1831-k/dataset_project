#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::accuracy_bps(const vector<Sample> &samples, const Model &model) {
    if (samples.empty()) {
        return 0;
    }
    i64 correct = 0;
    for (const Sample &item : samples) {
        pair<string, i64> hit = nearest_centroid(model, item.x, item.y);
        if (hit.first == item.label) {
            correct += 1;
        }
    }
    return correct * 10000 / static_cast<i64>(samples.size());
}

vector<string> engine::format_result(const Result &result) {
    if (!result.ok) {
        return {"ERR " + result.error};
    }
    if (result.kind == "REGISTER") {
        return {"REGISTER id=" + result.id + " class=" + result.label +
                " total=" + to_string(result.total)};
    }
    if (result.kind == "UPDATE") {
        return {"UPDATE id=" + result.id + " class=" + result.label +
                " total=" + to_string(result.total)};
    }
    if (result.kind == "REMOVE") {
        return {"REMOVE id=" + result.id + " total=" + to_string(result.total)};
    }
    if (result.kind == "TRAIN") {
        return {"TRAIN classes=" + to_string(result.classes) +
                " samples=" + to_string(result.samples) +
                " accuracy_bps=" + to_string(result.accuracy_bps)};
    }
    if (result.kind == "PREDICT") {
        return {"PREDICT class=" + result.label +
                " distance=" + to_string(result.distance) +
                " centroids=" + to_string(result.centroids)};
    }
    if (result.kind == "ROLLBACK") {
        string trained = result.trained ? "1" : "0";
        return {"ROLLBACK restored=" + to_string(result.restored) +
                " total=" + to_string(result.total) + " trained=" + trained};
    }
    if (result.kind == "LEADERBOARD") {
        vector<string> lines;
        for (size_t index = 0; index < result.rows.size(); ++index) {
            const ClassRow &row = result.rows[index];
            lines.push_back("LEADERBOARD rank=" + to_string(index + 1) +
                            " class=" + row.label +
                            " count=" + to_string(row.count) +
                            " centroid=" + to_string(row.cx) + "," +
                            to_string(row.cy) +
                            " spread=" + to_string(row.spread));
        }
        return lines;
    }
    return {"ERR INTERNAL"};
}
