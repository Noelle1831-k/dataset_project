#include "app.hpp"

using namespace std;

vector<const Asset *> rankedAssets(const Store &store, long long limit) {
    vector<const Asset *> ordered;
    for (const Asset &asset : store.assets) {
        ordered.push_back(&asset);
    }
    sort(ordered.begin(), ordered.end(), [](const Asset *left, const Asset *right) {
        long long leftScore = scoreOf(*left);
        long long rightScore = scoreOf(*right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left->assetId < right->assetId;
    });
    vector<const Asset *> chosen;
    size_t index = 0;
    while (index < ordered.size() && index < static_cast<size_t>(limit)) {
        chosen.push_back(ordered[index]);
        index += 1;
    }
    return chosen;
}

vector<string> reportTop(const Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    long long limit = 0;
    if (!parseInteger(args[0], 0, 1000, limit)) {
        return {"ERR ARG"};
    }
    vector<const Asset *> chosen = rankedAssets(store, limit);
    vector<string> lines;
    lines.push_back("TOP " + to_string(chosen.size()));
    int position = 1;
    for (const Asset *asset : chosen) {
        lines.push_back(
            "RANK " + to_string(position) + " " + to_string(asset->assetId) + " " +
            asset->name + " " + to_string(scoreOf(*asset)) + " " +
            to_string(asset->risk) + " " + to_string(asset->findings)
        );
        position += 1;
    }
    return lines;
}

int bestAssetId(const Store &store) {
    vector<const Asset *> chosen = rankedAssets(store, 1);
    if (chosen.empty()) {
        return -1;
    }
    return chosen[0]->assetId;
}
