#include "app.hpp"

#include <algorithm>
#include <string>

namespace ranking {

int score(const Session &session) {
    if (session.minutes <= 0) {
        return 0;
    }
    return (session.logged * 10000) / session.minutes;
}

std::vector<Session> orderByScore(std::vector<Session> sessions) {
    std::sort(sessions.begin(), sessions.end(), [](const Session &a, const Session &b) {
        int left = score(a);
        int right = score(b);
        if (left != right) {
            return left > right;
        }
        if (a.minutes != b.minutes) {
            return a.minutes > b.minutes;
        }
        return a.sid < b.sid;
    });
    return sessions;
}

std::vector<std::string> runRank(const Store &store, int topK) {
    std::vector<Session> ranked = orderByScore(store.ordered());
    int limit = topK < static_cast<int>(ranked.size()) ? topK : static_cast<int>(ranked.size());
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(limit));
    for (int i = 0; i < limit; ++i) {
        const Session &session = ranked[static_cast<std::size_t>(i)];
        lines.push_back("R " + std::to_string(i + 1) + " " + session.sid + " " +
                        std::to_string(score(session)));
    }
    return lines;
}

std::vector<Session> orderByPlan(std::vector<Session> sessions) {
    std::sort(sessions.begin(), sessions.end(), [](const Session &a, const Session &b) {
        if (a.priority != b.priority) {
            return a.priority > b.priority;
        }
        if (a.minutes != b.minutes) {
            return a.minutes < b.minutes;
        }
        return a.sid < b.sid;
    });
    return sessions;
}

std::vector<std::string> runPlan(const Store &store, int budget) {
    std::vector<Session> ordered = orderByPlan(store.ordered());
    int used = 0;
    std::vector<Session> picks;
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (ordered[i].minutes > budget - used) {
            continue;
        }
        used += ordered[i].minutes;
        picks.push_back(ordered[i]);
    }
    std::vector<std::string> lines;
    lines.push_back("PLAN " + std::to_string(used) + " " + std::to_string(picks.size()));
    for (std::size_t i = 0; i < picks.size(); ++i) {
        lines.push_back("PICK " + picks[i].sid + " " + std::to_string(picks[i].minutes));
    }
    return lines;
}

}
