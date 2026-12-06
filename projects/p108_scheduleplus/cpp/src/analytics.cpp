#include "app.hpp"

Stats summarize(const TaskStore &store) {
    Stats s;
    s.n = 0;
    s.minutes = 0;
    s.mean = 0;
    s.util = 0;
    s.hi = 0;
    s.lo = 0;
    std::vector<Task> all = store.allTasks();
    s.n = static_cast<int>(all.size());
    for (size_t i = 0; i < all.size(); i += 1) {
        s.minutes += all[i].duration;
        if (all[i].priority == 5) {
            s.hi += 1;
        }
        if (all[i].priority <= 2) {
            s.lo += 1;
        }
    }
    if (s.n > 0) {
        s.mean = s.minutes / s.n;
    }
    s.util = s.minutes * 10000 / 1440;
    return s;
}

std::vector<std::string> statsLine(const TaskStore &store) {
    Stats s = summarize(store);
    std::vector<std::string> out;
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "STATS n=%d minutes=%d mean=%d util=%d hi=%d lo=%d",
                  s.n, s.minutes, s.mean, s.util, s.hi, s.lo);
    out.push_back(std::string(buffer));
    return out;
}
