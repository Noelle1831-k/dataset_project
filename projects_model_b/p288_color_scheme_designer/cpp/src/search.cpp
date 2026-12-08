#include "common.hpp"

using namespace std;
using namespace engine;

vector<Color> engine::srch_filter(const vector<Color> &colors, const string &role,
                                  int low, int high) {
    vector<Color> selected;
    for (const Color &color : colors) {
        const bool role_match = role == "ALL" || color.role == role;
        if (role_match && low <= color.lum && color.lum <= high) {
            selected.push_back(color);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Color &a, const Color &b) {
        return a.ident < b.ident;
    });
    return selected;
}

vector<Color> engine::srch_leaderboard(const vector<Color> &colors, int limit) {
    vector<Color> ranked = colors;
    std::sort(ranked.begin(), ranked.end(), [](const Color &a, const Color &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.ident < b.ident;
    });
    if (limit >= 0 && static_cast<size_t>(limit) < ranked.size()) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
