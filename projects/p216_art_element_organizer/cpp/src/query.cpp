#include "app.hpp"

using namespace std;

bool Matches(const Asset &asset, const string &category, const string &tag) {
    if (category != "*" && asset.category != category) {
        return false;
    }
    if (tag == "*") {
        return true;
    }
    for (const string &label : asset.tags) {
        if (label == tag) {
            return true;
        }
    }
    return false;
}

vector<Asset> FilterAssets(const Store &store, const string &category,
                           const string &tag) {
    vector<Asset> selected;
    for (const Asset &asset : store.Ordered()) {
        if (Matches(asset, category, tag)) {
            selected.push_back(asset);
        }
    }
    return selected;
}
