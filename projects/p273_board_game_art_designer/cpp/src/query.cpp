#include "app.hpp"

using namespace std;

namespace artstudio {

string assetLine(const Asset &asset) {
    return "ASSET " + to_string(asset.id) + " " + asset.kind + " " +
           asset.name + " " + to_string(asset.palette) + " " +
           to_string(asset.complexity) + " " + to_string(asset.layer) +
           " " + to_string(asset.score());
}

bool matches(const Asset &asset, const string &kind, int low, int high) {
    if (kind != "all" && asset.kind != kind) {
        return false;
    }
    if (asset.complexity < low) {
        return false;
    }
    if (asset.layer > high) {
        return false;
    }
    return true;
}

vector<const Asset *> orderedMatches(const Store &store, const string &kind,
                                     int low, int high) {
    vector<const Asset *> selected;
    for (const auto &entry : store.items) {
        const Asset &asset = entry.second;
        if (matches(asset, kind, low, high)) {
            selected.push_back(&asset);
        }
    }
    sort(selected.begin(), selected.end(),
         [](const Asset *left, const Asset *right) {
             if (left->score() != right->score()) {
                 return left->score() > right->score();
             }
             return left->id < right->id;
         });
    return selected;
}

vector<string> queryAssets(Store &store, const vector<string> &args) {
    QueryArgs parsed{};
    string error;
    if (!parseQuery(args, parsed, error)) {
        return {error};
    }
    vector<const Asset *> selected =
        orderedMatches(store, parsed.kind, parsed.low, parsed.high);
    vector<string> lines{"OK " + to_string(selected.size())};
    for (const Asset *asset : selected) {
        lines.push_back(assetLine(*asset));
    }
    return lines;
}

}  // namespace artstudio
