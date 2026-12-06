#include "app.hpp"

long long avg_of(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int met_flag(const User &user) {
    if (user.goal > 0 && user.points >= user.goal) {
        return 1;
    }
    return 0;
}

std::string user_line(const User &user) {
    return "USER " + user.uid +
           " level=" + std::to_string(user.level) +
           " attempts=" + std::to_string(user.attempts) +
           " points=" + std::to_string(user.points) +
           " avg=" + std::to_string(avg_of(user.score_sum, user.attempts)) +
           " best=" + std::to_string(user.best) +
           " goal=" + std::to_string(user.goal) +
           " met=" + std::to_string(met_flag(user));
}

std::string skill_line(const std::string &name, long long attempts,
                       long long points, long long score_sum) {
    return "SKILL " + name +
           " attempts=" + std::to_string(attempts) +
           " points=" + std::to_string(points) +
           " avg=" + std::to_string(avg_of(score_sum, attempts));
}

std::string global_stats_line(const State &st) {
    long long points = total_points(st);
    return "STATS users=" + std::to_string(st.users.size()) +
           " exercises=" + std::to_string(st.exercises.size()) +
           " logs=" + std::to_string(st.logs.size()) +
           " points=" + std::to_string(points) +
           " avg=" + std::to_string(avg_of(points, static_cast<long long>(st.logs.size())));
}

std::string rank_line(int pos, const User &user, const SkillSlot &slot) {
    return "RANK " + std::to_string(pos) + " " + user.uid +
           " points=" + std::to_string(slot.points) +
           " attempts=" + std::to_string(slot.attempts) +
           " avg=" + std::to_string(avg_of(slot.score_sum, slot.attempts));
}
