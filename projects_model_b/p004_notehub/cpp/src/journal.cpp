#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::record(const RegistrySnapshot &state) {
    sequence_ += 1;
    frames_.push_back(Frame{sequence_, state});
    if (frames_.size() > limit_) frames_.erase(frames_.begin());
}

size_t Journal::available() const {
    return frames_.size();
}

Replay Journal::rollback(int steps, Registry &registry) {
    if (frames_.empty()) return Replay{Status::Empty, 0, 0};
    if (static_cast<size_t>(steps) > frames_.size()) {
        return Replay{Status::Range, 0, 0};
    }
    size_t start = frames_.size() - static_cast<size_t>(steps);
    RegistrySnapshot target = frames_[start].state;
    frames_.erase(frames_.begin() + static_cast<long>(start), frames_.end());
    registry.restore(target);
    return Replay{Status::Ok, steps, static_cast<int>(frames_.size())};
}
