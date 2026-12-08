#include "common.hpp"

using namespace std;
using namespace engine;

vector<Canvas> engine::orderCanvases(vector<Canvas> canvases) {
    sort(canvases.begin(), canvases.end(), [](const Canvas &left, const Canvas &right) {
        i64 leftScore = canvasScore(left);
        i64 rightScore = canvasScore(right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left.id < right.id;
    });
    return canvases;
}

vector<Canvas> engine::filterByTone(const vector<Canvas> &canvases, int low, int high) {
    vector<Canvas> matches;
    for (const Canvas &canvas : canvases) {
        if (canvas.tone >= low && canvas.tone <= high) {
            matches.push_back(canvas);
        }
    }
    return orderCanvases(matches);
}

vector<Canvas> engine::leaderboard(const vector<Canvas> &canvases, int limit) {
    vector<Canvas> eligible;
    for (const Canvas &canvas : canvases) {
        if (canvas.pattern.has_value()) {
            eligible.push_back(canvas);
        }
    }
    vector<Canvas> ranked = orderCanvases(eligible);
    if (static_cast<int>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

bool engine::matchesStyle(const Canvas &canvas, const string &style) {
    return canvas.pattern.has_value() && canvas.pattern.value().style == style;
}
