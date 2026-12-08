#include "common.hpp"

using namespace std;

namespace engine {

namespace {

constexpr i64 JOURNAL_DEPTH_MAX = 2048;

}  // namespace

i64 JournalLog::depth() const {
    return static_cast<i64>(frames_.size());
}

void JournalLog::push(const string &label, const vector<Entity> &snapshot) {
    if (frames_.size() >= static_cast<size_t>(JOURNAL_DEPTH_MAX)) {
        throw CliError{Status::Limit, "journal is full"};
    }
    frames_.emplace_back(label, snapshot);
}

string JournalLog::rollback(Registry &registry, i64 steps) {
    if (frames_.empty()) {
        throw CliError{Status::Empty, "no journal history"};
    }
    if (steps < 1 || steps > static_cast<i64>(frames_.size())) {
        throw CliError{Status::Range, "rollback depth"};
    }
    size_t index = frames_.size() - static_cast<size_t>(steps);
    auto frame = frames_[index];
    registry.restore(frame.second);
    frames_.erase(frames_.begin() + static_cast<std::ptrdiff_t>(index), frames_.end());
    return frame.first;
}

vector<string> JournalLog::labels() const {
    vector<string> names;
    for (const auto &frame : frames_) {
        names.push_back(frame.first);
    }
    return names;
}

}  // namespace engine
