#include "app.hpp"

using namespace std;

vector<string> reportRange(const Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG"};
    }
    long long minimum = 0;
    long long maximum = 0;
    if (!parseInteger(args[1], 0, 100, minimum)) {
        return {"ERR ARG"};
    }
    if (!parseInteger(args[2], 0, 100, maximum)) {
        return {"ERR ARG"};
    }
    if (minimum > maximum || !validKind(args[0])) {
        return {"ERR ARG"};
    }
    vector<const Asset *> selected;
    for (const Asset &asset : store.assets) {
        if (asset.kind == args[0] && asset.risk >= minimum && asset.risk <= maximum) {
            selected.push_back(&asset);
        }
    }
    sort(selected.begin(), selected.end(), [](const Asset *left, const Asset *right) {
        return left->assetId < right->assetId;
    });
    vector<string> lines;
    lines.push_back("RANGE " + to_string(selected.size()));
    for (const Asset *asset : selected) {
        lines.push_back(
            "ITEM " + to_string(asset->assetId) + " " + asset->name + " " + asset->kind + " " +
            to_string(asset->risk) + " " + to_string(scoreOf(*asset))
        );
    }
    return lines;
}

vector<int> matchingIds(const Store &store, const string &kind,
                        long long minimum, long long maximum) {
    vector<int> result;
    for (const Asset &asset : store.assets) {
        if (asset.kind == kind && asset.risk >= minimum && asset.risk <= maximum) {
            result.push_back(asset.assetId);
        }
    }
    sort(result.begin(), result.end());
    return result;
}
