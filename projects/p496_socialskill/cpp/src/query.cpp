#include "app.hpp"

std::string query_skill(const State &st, int skill) {
    long long attempts = 0;
    long long points = 0;
    long long score_sum = 0;
    for (size_t i = 0; i < st.users.size(); i++) {
        const SkillSlot &slot = st.users[i].skills[skill];
        attempts += slot.attempts;
        points += slot.points;
        score_sum += slot.score_sum;
    }
    return skill_line(skill_name(skill), attempts, points, score_sum);
}

std::vector<std::string> query_user(const State &st, const std::string &uid) {
    for (size_t i = 0; i < st.users.size(); i++) {
        if (st.users[i].uid == uid) {
            return std::vector<std::string>{user_line(st.users[i])};
        }
    }
    return std::vector<std::string>{"ERR UNKNOWN_USER"};
}

std::vector<std::string> query_command(const State &st,
                                       const std::vector<std::string> &args) {
    if (args.size() == 1) {
        if (args[0] == "STATS") {
            return std::vector<std::string>{global_stats_line(st)};
        }
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (args.size() == 2) {
        if (args[0] == "SKILL") {
            int skill = skill_index(args[1]);
            if (skill < 0) {
                return std::vector<std::string>{"ERR SKILL"};
            }
            return std::vector<std::string>{query_skill(st, skill)};
        }
        if (args[0] == "USER") {
            if (!is_ident(args[1])) {
                return std::vector<std::string>{"ERR ID"};
            }
            return query_user(st, args[1]);
        }
    }
    return std::vector<std::string>{"ERR ARGS"};
}
