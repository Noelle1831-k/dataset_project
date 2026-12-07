#include "app.hpp"

long long Frame::area() const {
    return static_cast<long long>(w) * static_cast<long long>(h);
}

Store::Store() {
    frames = std::vector<Frame>();
}

Frame *Store::find(const std::string &fid) {
    std::size_t index = 0;
    while (index < frames.size()) {
        if (frames[index].fid == fid) {
            return &frames[index];
        }
        ++index;
    }
    return nullptr;
}

bool Store::is_full() const {
    return static_cast<int>(frames.size()) >= CAPACITY;
}

bool Store::insert(const Frame &frame) {
    if (find(frame.fid) != nullptr) {
        return false;
    }
    if (is_full()) {
        return false;
    }
    frames.push_back(frame);
    return true;
}

Frame *Store::erase(const std::string &fid) {
    std::size_t index = 0;
    while (index < frames.size()) {
        if (frames[index].fid == fid) {
            frames.erase(frames.begin() + static_cast<long>(index));
            return nullptr;
        }
        ++index;
    }
    return nullptr;
}

int Store::count() const {
    return static_cast<int>(frames.size());
}

int Store::span_width() const {
    if (frames.empty()) {
        return 0;
    }
    int low = frames[0].x;
    int high = frames[0].x + frames[0].w;
    std::size_t index = 1;
    while (index < frames.size()) {
        const Frame &frame = frames[index];
        int left = frame.x;
        int right = frame.x + frame.w;
        if (left < low) {
            low = left;
        }
        if (right > high) {
            high = right;
        }
        ++index;
    }
    return high - low;
}

std::vector<Frame> &Store::all() {
    return frames;
}
