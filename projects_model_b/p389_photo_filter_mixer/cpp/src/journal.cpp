#include "common.hpp"

namespace engine {

using namespace std;

Journal::Journal(Registry &registry) : registry_(registry) {}

i64 Journal::size() const {
    return static_cast<i64>(entries_.size());
}

bool Journal::record_filter(const string &filter_id) {
    if (static_cast<int>(entries_.size()) >= MAX_HISTORY) {
        return false;
    }
    Snapshot snapshot{};
    snapshot.is_filter = true;
    snapshot.key = filter_id;
    const Filter *current = registry_.get_filter(filter_id);
    if (current != nullptr) {
        snapshot.filter = clone_filter(*current);
    }
    entries_.push_back(std::move(snapshot));
    return true;
}

bool Journal::record_image(const string &image_id) {
    if (static_cast<int>(entries_.size()) >= MAX_HISTORY) {
        return false;
    }
    Snapshot snapshot{};
    snapshot.is_filter = false;
    snapshot.key = image_id;
    const Image *current = registry_.get_image(image_id);
    if (current != nullptr) {
        snapshot.image = clone_image(*current);
    }
    entries_.push_back(std::move(snapshot));
    return true;
}

bool Journal::undo_one() {
    if (entries_.empty()) {
        return false;
    }
    Snapshot snapshot = std::move(entries_.back());
    entries_.pop_back();
    if (snapshot.is_filter) {
        registry_.drop_filter(snapshot.key);
        if (snapshot.filter.has_value()) {
            registry_.put_filter(clone_filter(snapshot.filter.value()));
        }
    } else {
        registry_.drop_image(snapshot.key);
        if (snapshot.image.has_value()) {
            registry_.put_image(clone_image(snapshot.image.value()));
        }
    }
    return true;
}

i64 Journal::rollback(i64 steps) {
    i64 undone = 0;
    while (undone < steps && undo_one()) {
        ++undone;
    }
    return undone;
}

}  // namespace engine
