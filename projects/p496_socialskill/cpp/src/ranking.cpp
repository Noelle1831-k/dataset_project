#include "app.hpp"

#include <algorithm>

std::vector<Candidate> collect_candidates(const State &st, int skill) {
    std::vector<Candidate> candidates;
    for (size_t i = 0; i < st.users.size(); i++) {
        const User &user = st.users[i];
        const SkillSlot &slot = user.skills[skill];
        if (slot.attempts == 0) {
            continue;
        }
        Candidate cand;
        cand.user = &user;
        cand.slot = &slot;
        candidates.push_back(cand);
    }
    return candidates;
}

bool compare_candidates(const Candidate &a, const Candidate &b) {
    if (a.slot->points != b.slot->points) {
        return a.slot->points > b.slot->points;
    }
    if (a.slot->attempts != b.slot->attempts) {
        return a.slot->attempts < b.slot->attempts;
    }
    return a.user->uid < b.user->uid;
}

std::vector<std::string> rank_command(const State &st,
                                      const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    int skill = skill_index(args[0]);
    if (skill < 0) {
        return std::vector<std::string>{"ERR SKILL"};
    }
    long long limit = 0;
    if (!parse_int(args[1], limit) || !in_range(limit, 1, 100)) {
        return std::vector<std::string>{"ERR K"};
    }
    std::vector<Candidate> candidates = collect_candidates(st, skill);
    if (candidates.size() == 0) {
        return std::vector<std::string>{"RANK EMPTY"};
    }
    std::sort(candidates.begin(), candidates.end(), compare_candidates);
    std::vector<std::string> lines;
    int pos = 1;
    for (size_t i = 0; i < candidates.size(); i++) {
        if (pos > static_cast<int>(limit)) {
            break;
        }
        lines.push_back(rank_line(pos, *candidates[i].user, *candidates[i].slot));
        pos += 1;
    }
    return lines;
}
