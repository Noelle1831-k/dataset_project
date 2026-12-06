#include "app.hpp"

std::vector<std::string> exerciseLines(const App &app, bool hasCategory, const std::string &category) {
    std::vector<std::string> lines;
    int count = 0;
    for (const auto &entry : app.exercises) {
        if (!hasCategory || entry.second.category == category) {
            count += 1;
        }
    }
    lines.push_back("EXLIST " + std::to_string(count));
    for (const auto &entry : app.exercises) {
        const Exercise &item = entry.second;
        if (hasCategory && item.category != category) {
            continue;
        }
        lines.push_back("EX " + item.id + " " + item.name + " " + item.category + " " +
                        std::to_string(item.minutes) + " " + std::to_string(item.intensity) + " " +
                        item.equipment + " " + std::to_string(item.calories) + " " +
                        std::to_string(item.popularity));
    }
    return lines;
}

std::string profileLine(const User &user) {
    return "USER " + user.id + " " + std::to_string(user.level) + " " + user.goal + " " +
           std::to_string(user.maxMinutes) + " " + user.equipment + " " +
           std::to_string(user.sessions) + " " + std::to_string(user.totalMinutes) + " " +
           std::to_string(user.totalCalories);
}

std::vector<std::string> planLines(const Plan &plan) {
    std::vector<std::string> lines;
    lines.push_back("PLAN " + plan.id + " " + plan.userId + " " +
                    std::to_string(plan.items.size()) + " " + std::to_string(plan.minutes) + " " +
                    std::to_string(plan.calories));
    for (const PlanItem &item : plan.items) {
        lines.push_back("ITEM " + item.id + " " + std::to_string(item.minutes) + " " +
                        std::to_string(item.intensity));
    }
    return lines;
}
