#include "app.hpp"

int scoreOf(const Asset &asset) {
    return assetScore(asset);
}

bool assetLess(const Asset *left, const Asset *right) {
    int leftScore = scoreOf(*left);
    int rightScore = scoreOf(*right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    int leftArea = left->width * left->height;
    int rightArea = right->width * right->height;
    if (leftArea != rightArea) {
        return leftArea > rightArea;
    }
    if (left->id == right->id) {
        return false;
    }
    return left->id < right->id;
}

std::vector<const Asset *> orderAssets(const std::vector<const Asset *> &assets) {
    std::vector<const Asset *> rows = assets;
    std::sort(rows.begin(), rows.end(), assetLess);
    return rows;
}

std::vector<const Asset *> topAssets(const State &state, int count,
                                     const std::string &wanted, bool hasWanted) {
    std::vector<const Asset *> filtered;
    for (const Asset &asset : state.assets) {
        if (!hasWanted || (asset.exports > 0 && asset.last_format == wanted)) {
            filtered.push_back(&asset);
        }
    }
    std::vector<const Asset *> rows = orderAssets(filtered);
    if (static_cast<int>(rows.size()) > count) {
        rows.resize(static_cast<size_t>(count));
    }
    return rows;
}
