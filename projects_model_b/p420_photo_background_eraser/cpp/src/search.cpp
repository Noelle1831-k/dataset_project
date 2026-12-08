#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool state_matches(const Image &image, const string &wanted) {
    return wanted == "all" || state_of(image) == wanted;
}

bool coverage_less(Image *left, Image *right) {
    int left_bp = coverage_bp(*left);
    int right_bp = coverage_bp(*right);
    if (left_bp != right_bp) {
        return left_bp > right_bp;
    }
    int left_erased = erased_count(*left);
    int right_erased = erased_count(*right);
    if (left_erased != right_erased) {
        return left_erased > right_erased;
    }
    return left->id < right->id;
}

bool erased_less(Image *left, Image *right) {
    int left_erased = erased_count(*left);
    int right_erased = erased_count(*right);
    if (left_erased != right_erased) {
        return left_erased > right_erased;
    }
    int left_bp = coverage_bp(*left);
    int right_bp = coverage_bp(*right);
    if (left_bp != right_bp) {
        return left_bp > right_bp;
    }
    return left->id < right->id;
}

bool id_less(Image *left, Image *right) {
    return left->id < right->id;
}
}

search::Board search::leaderboard(Registry &registry, const string &state,
                                  const string &metric, int top) {
    Board board;
    vector<Image *> matched;
    for (Image *image : registry.all()) {
        if (state_matches(*image, state)) {
            matched.push_back(image);
        }
    }
    if (metric == "coverage") {
        sort(matched.begin(), matched.end(), coverage_less);
    } else if (metric == "erased") {
        sort(matched.begin(), matched.end(), erased_less);
    } else {
        sort(matched.begin(), matched.end(), id_less);
    }
    board.matched = matched.size();
    size_t shown = min(matched.size(), static_cast<size_t>(top));
    board.rows.assign(matched.begin(), matched.begin() + shown);
    return board;
}
