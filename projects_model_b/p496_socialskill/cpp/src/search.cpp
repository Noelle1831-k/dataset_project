#include "common.hpp"

namespace engine {

std::vector<std::string> leaderboard(const Registry &registry, const std::string &skill,
                                     i64 limit) {
    if (registry.count() == 0) throw ProtocolError("EMPTY");
    std::vector<const User *> users = registry.allUsers();
    std::sort(users.begin(), users.end(), [&skill](const User *left, const User *right) {
        i64 a = left->points.at(skill);
        i64 b = right->points.at(skill);
        if (a != b) return a > b;
        return left->uid < right->uid;
    });
    std::vector<std::string> lines;
    i64 shown = std::min(limit, static_cast<i64>(users.size()));
    for (i64 i = 0; i < shown; ++i) {
        const User &user = *users[static_cast<std::size_t>(i)];
        lines.push_back("RANK " + std::to_string(i + 1) + " " + user.uid + " " +
                        std::to_string(user.points.at(skill)));
    }
    return lines;
}

i64 compatibility(const User &left, const User &right) {
    i64 score = 0;
    for (const auto &skill : skills()) {
        i64 a = skillPct(left.points.at(skill), left.goals.at(skill));
        i64 b = skillPct(right.points.at(skill), right.goals.at(skill));
        i64 delta = a > b ? a - b : b - a;
        score += BASIS - delta;
    }
    return score;
}

std::vector<std::string> matchPeer(const Registry &registry, const std::string &uid) {
    const User &user = registry.at(uid);
    std::vector<const User *> peers;
    for (const User *candidate : registry.allUsers()) {
        if (candidate->uid != uid) peers.push_back(candidate);
    }
    if (peers.empty()) throw ProtocolError("EMPTY");
    const User *best = peers.front();
    i64 bestScore = compatibility(user, *best);
    for (const User *peer : peers) {
        i64 score = compatibility(user, *peer);
        if (score > bestScore || (score == bestScore && peer->uid < best->uid)) {
            best = peer;
            bestScore = score;
        }
    }
    return {"MATCH " + best->uid + " score=" + std::to_string(bestScore) +
            " peer_focus=" + best->focus};
}

}  // namespace engine
