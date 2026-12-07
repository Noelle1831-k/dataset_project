#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Summary {
    i64 count = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 risk = 0;
};

Summary summarize(const vector<Device>& devices) {
    vector<i64> scores;
    scores.reserve(devices.size());
    i64 risk = 0;
    for (const Device& device : devices) {
        scores.push_back(device.score);
        risk += device.risk;
    }
    sort(scores.begin(), scores.end());
    Summary summary;
    summary.count = static_cast<i64>(scores.size());
    if (!scores.empty()) {
        i64 total = 0;
        for (i64 value : scores) total += value;
        summary.avg = total / summary.count;
        if (summary.count % 2 == 1) {
            summary.median = scores[static_cast<size_t>(summary.count / 2)];
        } else {
            const size_t mid = static_cast<size_t>(summary.count / 2);
            summary.median = (scores[mid - 1] + scores[mid]) / 2;
        }
        const size_t p90Index = static_cast<size_t>(((summary.count - 1) * 90) / 100);
        summary.p90 = scores[p90Index];
    }
    summary.risk = risk;
    return summary;
}
}  // namespace

vector<string> engine::handleReport(const Registry& registry,
                                    const vector<string>& tokens) {
    const map<string, string> options = decodeOptions(tokens);
    const string mode = options.count("mode") == 0 ? "summary" : options.at("mode");
    if (mode != "summary" && mode != "leaderboard") throw CommandError("BAD_OPTION");
    i64 top = 5;
    if (options.count("top") != 0) {
        if (mode != "leaderboard") throw CommandError("BAD_OPTION");
        top = decodeInteger(options.at("top"), 1, 20, "BAD_OPTION");
    }
    for (const auto& item : options) {
        if (item.first != "mode" && item.first != "top") throw CommandError("BAD_OPTION");
    }
    const vector<Device> devices = registry.all();
    if (mode == "summary") {
        const Summary summary = summarize(devices);
        const StatusCounts counts = registry.statusCounts();
        return {"OK REPORT count=" + to_string(summary.count) +
                " active=" + to_string(counts.active) +
                " quarantined=" + to_string(counts.quarantined) +
                " offline=" + to_string(counts.offline) +
                " avg=" + to_string(summary.avg) +
                " median=" + to_string(summary.median) +
                " p90=" + to_string(summary.p90) +
                " risk=" + to_string(summary.risk)};
    }
    vector<Device> ranked = devices;
    sort(ranked.begin(), ranked.end(), [](const Device& left, const Device& right) {
        if (left.risk != right.risk) return left.risk > right.risk;
        if (left.score != right.score) return left.score > right.score;
        return left.id < right.id;
    });
    vector<string> lines;
    const size_t shown = min(ranked.size(), static_cast<size_t>(top));
    lines.push_back("OK REPORT count=" + to_string(shown) + " mode=leaderboard");
    for (size_t index = 0; index < shown; ++index) {
        const Device& device = ranked[index];
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + device.id +
                        " score=" + to_string(device.score) + " risk=" +
                        to_string(device.risk) + " status=" + device.status);
    }
    return lines;
}
