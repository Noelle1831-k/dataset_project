#include "common.hpp"

using namespace std;

namespace engine {

Routine::Routine() {
    logs.fill(-1);
}

Routine make_routine(const string &id, const string &name, i64 target,
                     i64 priority, i64 days_mask) {
    Routine routine;
    routine.id = id;
    routine.name = name;
    routine.target = target;
    routine.priority = priority;
    routine.days_mask = days_mask;
    return routine;
}

bool is_scheduled(i64 days_mask, int slot) {
    i64 bit = static_cast<i64>(1) << (slot % DAYS_PER_CYCLE);
    return (days_mask & bit) != 0;
}

i64 scheduled_count(i64 days_mask) {
    i64 count = 0;
    i64 bits = days_mask;
    while (bits > 0) {
        count += bits & 1;
        bits >>= 1;
    }
    return count * 4;
}

string days_label(i64 days_mask) {
    const char *names[DAYS_PER_CYCLE] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
    string label;
    for (int index = 0; index < DAYS_PER_CYCLE; ++index) {
        i64 bit = static_cast<i64>(1) << index;
        if ((days_mask & bit) == 0) {
            continue;
        }
        if (!label.empty()) {
            label += ",";
        }
        label += names[index];
    }
    return label;
}

string status_for(i64 logged, i64 adherence) {
    if (logged == 0) {
        return "NO_DATA";
    }
    if (adherence >= 7000) {
        return "ON_TRACK";
    }
    if (adherence >= 4000) {
        return "AT_RISK";
    }
    return "OFF_TRACK";
}

} // namespace engine
