#include "app.hpp"

using namespace std;

namespace artstudio {

bool assetCompare(const Asset *left, const Asset *right) {
    if (left->score() != right->score()) {
        return left->score() > right->score();
    }
    return left->id < right->id;
}

vector<string> rankAssets(Store &store, const vector<string> &args) {
    RankArgs parsed{};
    string error;
    if (!parseRank(args, parsed, error)) {
        return {error};
    }
    vector<const Asset *> selected;
    for (const auto &entry : store.items) {
        const Asset &asset = entry.second;
        if (parsed.kind == "all" || asset.kind == parsed.kind) {
            selected.push_back(&asset);
        }
    }
    sort(selected.begin(), selected.end(), assetCompare);
    int shown = min(static_cast<int>(selected.size()), parsed.limit);
    vector<string> lines{"OK " + to_string(shown)};
    for (int i = 0; i < shown; ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " " +
                        to_string(selected[i]->id) + " " +
                        to_string(selected[i]->score()));
    }
    return lines;
}

}  // namespace artstudio
