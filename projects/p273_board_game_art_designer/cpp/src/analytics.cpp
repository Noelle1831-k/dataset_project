#include "app.hpp"

using namespace std;

namespace artstudio {

int medianValue(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

const Asset *bestAsset(const vector<const Asset *> &assets) {
    if (assets.empty()) {
        return nullptr;
    }
    const Asset *best = assets[0];
    for (const Asset *asset : assets) {
        if (assetCompare(asset, best)) {
            best = asset;
        }
    }
    return best;
}

vector<string> statsCommand(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    vector<const Asset *> assets;
    for (const auto &entry : store.items) {
        assets.push_back(&entry.second);
    }
    int count = static_cast<int>(assets.size());
    if (count == 0) {
        return {"STATS 0 0 0 0 0 0 0 0"};
    }
    int complexitySum = 0;
    int scoreSum = 0;
    int layerSum = 0;
    vector<int> complexities;
    set<int> palettes;
    for (const Asset *asset : assets) {
        complexitySum += asset->complexity;
        scoreSum += asset->score();
        layerSum += asset->layer;
        complexities.push_back(asset->complexity);
        palettes.insert(asset->palette);
    }
    int meanBp = complexitySum * 10000 / count;
    int median = medianValue(complexities);
    const Asset *best = bestAsset(assets);
    int layerBp = layerSum * 10000 / count;
    string line = "STATS " + to_string(count) + " " +
                  to_string(complexitySum) + " " + to_string(meanBp) + " " +
                  to_string(median) + " " + to_string(scoreSum) + " " +
                  to_string(best->id) + " " +
                  to_string(static_cast<int>(palettes.size())) + " " +
                  to_string(layerBp);
    return {line};
}

}  // namespace artstudio
