#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool rank_less(const Frame &left, const Frame &right) {
    if (left.area() != right.area()) {
        return left.area() > right.area();
    }
    if (left.border != right.border) {
        return left.border > right.border;
    }
    if (left.zorder != right.zorder) {
        return left.zorder < right.zorder;
    }
    return left.photo < right.photo;
}

vector<Frame> rank_frames(const vector<Frame> &frames, int limit) {
    vector<Frame> ordered;
    if (limit <= 0 || frames.empty()) {
        return ordered;
    }
    ordered = frames;
    std::sort(ordered.begin(), ordered.end(), rank_less);
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

int count_bordered(const vector<Frame> &frames) {
    int count = 0;
    for (size_t i = 0; i < frames.size(); ++i) {
        if (frames[i].border >= 1) {
            ++count;
        }
    }
    return count;
}

Frame *largest_frame(vector<Frame> &frames) {
    if (frames.empty()) {
        return nullptr;
    }
    size_t best = 0;
    for (size_t i = 1; i < frames.size(); ++i) {
        if (rank_less(frames[i], frames[best])) {
            best = i;
        }
    }
    return &frames[best];
}

}  // namespace engine
