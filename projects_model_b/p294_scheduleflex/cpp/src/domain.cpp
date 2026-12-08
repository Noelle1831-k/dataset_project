#include "common.hpp"

namespace engine {

TaskRecord Task::toRecord() const {
    return TaskRecord{id, name, prio, dur, deadline, start};
}

Task taskFromRecord(const TaskRecord &record) {
    return Task{record.id, record.name, record.prio, record.dur, record.deadline,
                record.start};
}

bool validValues(const std::string &name, i64 prio, i64 dur, i64 deadline) {
    return !name.empty() && prio >= PRIORITY_MIN && prio <= PRIORITY_MAX &&
           dur >= DURATION_MIN && dur <= DURATION_MAX && deadline >= 0 &&
           deadline <= HORIZON_END;
}

bool validWindow(i64 begin, i64 end) {
    return begin >= 0 && begin < end && end <= HORIZON_END;
}

bool fitsWindow(i64 start, i64 dur, i64 begin, i64 end) {
    return start >= begin && start + dur <= end;
}

bool overlaps(i64 start, i64 dur, i64 otherStart, i64 otherDur) {
    return start < otherStart + otherDur && otherStart < start + dur;
}

bool intervalConflicts(i64 start, i64 dur,
                       const std::vector<std::pair<i64, i64>> &reservations) {
    for (const auto &reservation : reservations) {
        if (overlaps(start, dur, reservation.first, reservation.second)) {
            return true;
        }
    }
    return false;
}

}  // namespace engine
