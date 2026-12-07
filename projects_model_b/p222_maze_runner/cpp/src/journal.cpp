#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::clear() {
    events.clear();
}

size_t JournalLog::size() const {
    return events.size();
}

void JournalLog::record_move(int row_value, int col_value, i64 steps_value,
                             bool finished_value) {
    Event entry;
    entry.kind = EventKind::Move;
    entry.row = row_value;
    entry.col = col_value;
    entry.steps = steps_value;
    entry.finished = finished_value;
    events.push_back(entry);
}

void JournalLog::record_collect(int row_value, int col_value, i64 stars_value,
                                i64 distance_value) {
    Event entry;
    entry.kind = EventKind::Collect;
    entry.row = row_value;
    entry.col = col_value;
    entry.stars = stars_value;
    entry.distance = distance_value;
    events.push_back(entry);
}

bool JournalLog::pop_last(Event &out) {
    if (events.empty()) {
        return false;
    }
    out = events.back();
    events.pop_back();
    return true;
}

}  // namespace engine
