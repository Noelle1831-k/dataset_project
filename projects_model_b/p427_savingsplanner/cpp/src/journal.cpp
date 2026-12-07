#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t capacity) : capacity_(capacity) {}

size_t Journal::depth() const {
    return entries_.size();
}

size_t Journal::capture(const Registry &registry) {
    if (entries_.size() >= capacity_) {
        entries_.pop_front();
    }
    entries_.push_back(registry);
    return entries_.size();
}

size_t Journal::rollback(Registry &registry, i64 steps) {
    if (steps < 1) {
        throw ProtocolError(Code::Range);
    }
    if (static_cast<size_t>(steps) > entries_.size()) {
        throw ProtocolError(Code::NoHistory);
    }
    size_t index = entries_.size() - static_cast<size_t>(steps);
    registry.restore(entries_[index]);
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(index), entries_.end());
    return static_cast<size_t>(steps);
}

string Journal::describe() const {
    ostringstream out;
    out << "depth=" << entries_.size() << " capacity=" << capacity_;
    return out.str();
}
