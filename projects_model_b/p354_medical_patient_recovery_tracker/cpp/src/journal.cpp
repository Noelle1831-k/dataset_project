#include "common.hpp"

using namespace std;
using namespace engine;

Event::Event(i64 index, const std::string &owner, const std::string &label,
             const Patient *snapshot, i64 position)
    : seq(index), pid(owner), kind(label), has_prev(snapshot != nullptr), slot(position) {
    if (snapshot != nullptr) {
        prev = snapshot->clone();
    }
}

void JournalLog::record(const std::string &pid, const std::string &kind,
                        const Patient *prev, i64 slot) {
    events.push_back(Event(next_seq, pid, kind, prev, slot));
    next_seq += 1;
}

i64 JournalLog::size() const {
    return static_cast<i64>(events.size());
}

i64 JournalLog::archived_count() const {
    return static_cast<i64>(archived.size());
}

bool JournalLog::is_empty() const {
    return events.empty();
}

std::vector<const Event *> JournalLog::last_for(const std::string &pid, i64 steps) const {
    vector<const Event *> picked;
    for (size_t index = events.size(); index > 0; --index) {
        const Event &event = events[index - 1];
        if (event.pid == pid) {
            picked.push_back(&event);
            if (static_cast<i64>(picked.size()) == steps) {
                break;
            }
        }
    }
    reverse(picked.begin(), picked.end());
    return picked;
}

std::vector<const Event *> JournalLog::last_global(i64 steps) const {
    vector<const Event *> picked;
    i64 count = steps;
    if (count > static_cast<i64>(events.size())) {
        count = static_cast<i64>(events.size());
    }
    for (i64 offset = count; offset > 0; --offset) {
        picked.push_back(&events[events.size() - static_cast<size_t>(offset)]);
    }
    return picked;
}

i64 JournalLog::drop(const std::vector<const Event *> &batch) {
    vector<i64> doomed;
    for (size_t index = 0; index < batch.size(); ++index) {
        doomed.push_back(batch[index]->seq);
    }
    vector<Event> kept;
    for (size_t index = 0; index < events.size(); ++index) {
        i64 seq = events[index].seq;
        if (find(doomed.begin(), doomed.end(), seq) == doomed.end()) {
            kept.push_back(events[index]);
        } else {
            archived.push_back(events[index]);
        }
    }
    events = kept;
    return static_cast<i64>(batch.size());
}
