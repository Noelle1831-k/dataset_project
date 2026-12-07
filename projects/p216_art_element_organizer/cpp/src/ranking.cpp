#include "app.hpp"

using namespace std;

bool CompareAssets(const Asset &left, const Asset &right) {
    if (left.weight != right.weight) {
        return left.weight > right.weight;
    }
    return left.asset_id < right.asset_id;
}

vector<Asset> SortAssets(vector<Asset> assets) {
    sort(assets.begin(), assets.end(), CompareAssets);
    return assets;
}

vector<Asset> RankAssets(const Store &store, int limit, const string &tag) {
    vector<Asset> candidates = SortAssets(FilterAssets(store, "*", tag));
    if (limit < static_cast<int>(candidates.size())) {
        candidates.resize(static_cast<size_t>(limit));
    }
    return candidates;
}

vector<string> RankLines(const Store &store, int limit, const string &tag) {
    vector<Asset> selected = RankAssets(store, limit, tag);
    vector<string> lines;
    lines.push_back("OK RANK " + to_string(selected.size()));
    int position = 1;
    for (const Asset &asset : selected) {
        lines.push_back("RANK " + to_string(position) + " " + asset.asset_id +
                        " " + to_string(asset.weight));
        position += 1;
    }
    return lines;
}
