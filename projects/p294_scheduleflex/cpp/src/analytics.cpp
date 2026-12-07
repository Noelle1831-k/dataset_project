#include "app.hpp"

long long median_duration(const Store &st) {
    std::vector<long long> durations;
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        durations.push_back(it->second.duration);
    }
    if (durations.empty()) {
        return 0;
    }
    std::sort(durations.begin(), durations.end());
    std::size_t index = (durations.size() - 1) / 2;
    return durations[index];
}

long long mean_priority(const Store &st) {
    long long total = 0;
    long long count = 0;
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        total += it->second.priority;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

long long utilisation_bp(long long booked, long long capacity) {
    if (capacity <= 0) {
        return 0;
    }
    return booked * 10000 / capacity;
}

std::string stats_line(const Store &st) {
    long long scheduled = 0;
    long long pending = 0;
    long long booked = 0;
    long long late = 0;
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        const Task &task = it->second;
        if (task.start < 0) {
            pending += 1;
            continue;
        }
        scheduled += 1;
        booked += task.duration;
        if (task.start + task.duration > task.deadline) {
            late += 1;
        }
    }
    long long capacity = usable_capacity(st);
    long long util = utilisation_bp(booked, capacity);
    long long mean_pri = mean_priority(st);
    long long med_dur = median_duration(st);
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer),
                  "STATS scheduled=%lld pending=%lld booked=%lld capacity=%lld util=%lld mean_pri=%lld med_dur=%lld late=%lld",
                  scheduled, pending, booked, capacity, util, mean_pri, med_dur, late);
    return std::string(buffer);
}
