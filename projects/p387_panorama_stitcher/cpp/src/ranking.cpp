#include "app.hpp"

#include <algorithm>

long long area_of(const Frame &frame) {
    return static_cast<long long>(frame.w) * static_cast<long long>(frame.h);
}

static bool align_less(Frame *left, Frame *right) {
    if (left->x != right->x) {
        return left->x < right->x;
    }
    if (left->y != right->y) {
        return left->y < right->y;
    }
    return left->fid < right->fid;
}

static bool rank_less(Frame *left, Frame *right) {
    long long left_area = area_of(*left);
    long long right_area = area_of(*right);
    if (left_area != right_area) {
        return left_area > right_area;
    }
    if (left->lum != right->lum) {
        return left->lum > right->lum;
    }
    return left->fid < right->fid;
}

std::vector<Frame *> order_for_align(Store &store) {
    std::vector<Frame *> frames;
    std::vector<Frame> &all = store.all();
    std::size_t index = 0;
    while (index < all.size()) {
        frames.push_back(&all[index]);
        ++index;
    }
    std::sort(frames.begin(), frames.end(), align_less);
    return frames;
}

std::vector<Frame *> rank_frames(Store &store, int limit) {
    std::vector<Frame *> frames;
    std::vector<Frame> &all = store.all();
    std::size_t index = 0;
    while (index < all.size()) {
        frames.push_back(&all[index]);
        ++index;
    }
    std::sort(frames.begin(), frames.end(), rank_less);
    if (limit >= 0 && static_cast<std::size_t>(limit) < frames.size()) {
        frames.resize(static_cast<std::size_t>(limit));
    }
    return frames;
}

std::vector<std::string> rank_ids(Store &store, int limit) {
    std::vector<Frame *> chosen = rank_frames(store, limit);
    std::vector<std::string> labels;
    std::size_t index = 0;
    while (index < chosen.size()) {
        labels.push_back(chosen[index]->fid);
        ++index;
    }
    return labels;
}
