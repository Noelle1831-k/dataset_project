#include "app.hpp"

std::string globalStats(const App &app) {
    Counts counts = globalCounts(app);
    return "STATS ex=" + std::to_string(counts.exercises) + " users=" + std::to_string(counts.users) +
           " plans=" + std::to_string(counts.plans) + " completed=" + std::to_string(counts.completed) +
           " minutes=" + std::to_string(counts.minutes) + " calories=" + std::to_string(counts.calories);
}

bool userStats(const App &app, const std::string &uid, std::string &line) {
    auto found = app.users.find(uid);
    if (found == app.users.end()) {
        return false;
    }
    int plans = 0;
    for (const auto &entry : app.plans) {
        if (entry.second.userId == uid) {
            plans += 1;
        }
    }
    const User &user = found->second;
    line = "STATS uid=" + uid + " sessions=" + std::to_string(user.sessions) +
           " plans=" + std::to_string(plans) + " minutes=" + std::to_string(user.totalMinutes) +
           " calories=" + std::to_string(user.totalCalories);
    return true;
}

std::vector<std::string> topLines(const std::vector<Exercise> &items) {
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(items.size()));
    int position = 1;
    for (const Exercise &item : items) {
        lines.push_back("RANK " + std::to_string(position) + " " + item.id + " " +
                        std::to_string(item.popularity) + " " + std::to_string(item.intensity) + " " +
                        std::to_string(item.calories));
        position += 1;
    }
    return lines;
}
