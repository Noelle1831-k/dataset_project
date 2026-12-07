#include "app.hpp"

using namespace std;

StatsReport::StatsReport()
    : count(0), total(0), mean(0), minimum(0), maximum(0) {}

StatsReport Summarize(const Store &store, const string &category) {
    StatsReport report;
    vector<Asset> assets = FilterAssets(store, category, "*");
    for (size_t index = 0; index < assets.size(); ++index) {
        const Asset &asset = assets[index];
        report.total += asset.weight;
        if (index == 0 || asset.weight < report.minimum) {
            report.minimum = asset.weight;
        }
        if (index == 0 || asset.weight > report.maximum) {
            report.maximum = asset.weight;
        }
        for (const string &tag : asset.tags) {
            report.tags[tag] += 1;
        }
    }
    report.count = static_cast<int>(assets.size());
    if (report.count > 0) {
        report.mean = report.total / report.count;
    }
    return report;
}

vector<string> StatsLines(const Store &store, const string &category) {
    StatsReport report = Summarize(store, category);
    struct TagEntry {
        string tag;
        int amount;
    };
    vector<TagEntry> entries;
    for (map<string, int>::const_iterator it = report.tags.begin();
         it != report.tags.end(); ++it) {
        TagEntry entry;
        entry.tag = it->first;
        entry.amount = it->second;
        entries.push_back(entry);
    }
    sort(entries.begin(), entries.end(),
         [](const TagEntry &left, const TagEntry &right) {
             if (left.amount != right.amount) {
                 return left.amount > right.amount;
             }
             return left.tag < right.tag;
         });
    vector<string> lines;
    lines.push_back("OK STATS " + to_string(report.count) + " " +
                    to_string(report.total) + " " + to_string(report.mean) +
                    " " + to_string(report.minimum) + " " +
                    to_string(report.maximum));
    for (const TagEntry &entry : entries) {
        lines.push_back("TAGCOUNT " + entry.tag + " " +
                        to_string(entry.amount));
    }
    return lines;
}
