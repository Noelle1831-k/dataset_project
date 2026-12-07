#include "common.hpp"

namespace engine {

void Journal::reset(const Frame &frame) {
    frames.clear();
    frames[0] = frame;
    seq = 0;
}

i64 Journal::bump(const Frame &frame) {
    seq += 1;
    frames[seq] = frame;
    while (static_cast<i64>(frames.size()) > kMaxSnapshots) {
        std::map<i64, Frame>::iterator it = frames.begin();
        if (it->first == 0) {
            ++it;
        }
        if (it == frames.end()) {
            break;
        }
        frames.erase(it);
    }
    return seq;
}

bool Journal::has(i64 target) const {
    return frames.find(target) != frames.end();
}

const Frame *Journal::restore(i64 target) {
    std::map<i64, Frame>::iterator it = frames.find(target);
    if (it == frames.end()) {
        return nullptr;
    }
    seq = target;
    return &it->second;
}

i64 Journal::size() const {
    return static_cast<i64>(frames.size());
}

}  // namespace engine
