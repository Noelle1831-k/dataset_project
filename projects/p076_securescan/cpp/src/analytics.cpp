#include "app.hpp"

using namespace std;

long long scoreOf(const Asset &asset) {
    return asset.risk * 10 + asset.threatPoints + asset.maxSeverity * 5 + asset.drift * 20;
}

vector<string> reportStats(const Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARG"};
    }
    int count = assetCount(store);
    long long totalRisk = 0;
    long long totalFindings = 0;
    long long totalDrift = 0;
    int tampered = 0;
    int clean = 0;
    long long maximum = 0;
    for (const Asset &asset : store.assets) {
        totalRisk += asset.risk;
        totalFindings += asset.findings;
        totalDrift += asset.drift;
        if (asset.tampered == 1) {
            tampered += 1;
        }
        if (asset.findings == 0 && asset.drift == 0) {
            clean += 1;
        }
        if (asset.risk > maximum) {
            maximum = asset.risk;
        }
    }
    long long average = 0;
    if (count > 0) {
        average = totalRisk / count;
    }
    string text =
        "STATS assets=" + to_string(count) +
        " findings=" + to_string(totalFindings) +
        " alerts=" + to_string(store.alerts.size()) +
        " avgRisk=" + to_string(average) +
        " maxRisk=" + to_string(maximum) +
        " drift=" + to_string(totalDrift) +
        " tampered=" + to_string(tampered) +
        " clean=" + to_string(clean);
    return {text};
}

vector<string> reportAlerts(const Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    long long limit = 0;
    if (!parseInteger(args[0], 0, 1000, limit)) {
        return {"ERR ARG"};
    }
    vector<const Alert *> chosen;
    int index = static_cast<int>(store.alerts.size()) - 1;
    while (index >= 0 && chosen.size() < static_cast<size_t>(limit)) {
        chosen.push_back(&store.alerts[index]);
        index -= 1;
    }
    vector<string> lines;
    lines.push_back("ALERTS " + to_string(chosen.size()));
    for (const Alert *alert : chosen) {
        lines.push_back(
            "ALERT " + to_string(alert->alertId) + " " + alert->kind + " " +
            to_string(alert->assetId) + " " + to_string(alert->severity) + " " + alert->detail
        );
    }
    return lines;
}

map<int, long long> assetScoreMap(const Store &store) {
    map<int, long long> result;
    for (const Asset &asset : store.assets) {
        result[asset.assetId] = scoreOf(asset);
    }
    return result;
}
