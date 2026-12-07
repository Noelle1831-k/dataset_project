#include "common.hpp"
#include <algorithm>
using namespace std;
using namespace engine;

namespace engine {

Summary summarize(const vector<i64> &scores) {
    Summary summary;
    if (scores.empty()) {
        return summary;
    }
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    size_t count = ordered.size();
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    summary.count = static_cast<i64>(count);
    summary.mean = total / static_cast<i64>(count);
    if (count % 2 == 1) {
        summary.median = ordered[count / 2];
    } else {
        summary.median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    return summary;
}

string structureSummary(const Colony &colony) {
    static const vector<string> order = {
        "extractor", "farm", "habitat", "lab", "solar"};
    vector<string> parts;
    for (const string &kind : order) {
        i64 level = structureLevel(colony, kind);
        if (level > 0) {
            parts.push_back(kind + ":" + to_string(level));
        }
    }
    if (parts.empty()) {
        return "none";
    }
    string joined;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) {
            joined += ",";
        }
        joined += parts[i];
    }
    return joined;
}

string statusLine(const Colony &colony) {
    return "STATUS id=" + colony.id + " planet=" + colony.planet + " tick="
        + to_string(colony.tick) + " pop=" + to_string(colony.pop) + "/"
        + to_string(colonyCapacity(colony)) + " credits=" + to_string(colony.credits)
        + " minerals=" + to_string(colony.minerals) + " food=" + to_string(colony.food)
        + " oxygen=" + to_string(colony.oxygen) + " research=" + to_string(colony.research)
        + " structures=" + structureSummary(colony) + " score=" + to_string(colonyScore(colony));
}

vector<string> rankLines(const vector<Colony *> &colonies) {
    vector<string> lines;
    if (colonies.empty()) {
        lines.push_back("RANK count=0 mean=0 median=0");
        return lines;
    }
    vector<i64> scores;
    for (const Colony *colony : colonies) {
        scores.push_back(colonyScore(*colony));
    }
    Summary summary = summarize(scores);
    lines.push_back("RANK count=" + to_string(summary.count) + " mean="
                    + to_string(summary.mean) + " median=" + to_string(summary.median));
    for (size_t i = 0; i < colonies.size(); ++i) {
        lines.push_back("#" + to_string(i + 1) + " " + colonies[i]->id + " score="
                        + to_string(colonyScore(*colonies[i])));
    }
    return lines;
}

} // namespace engine
