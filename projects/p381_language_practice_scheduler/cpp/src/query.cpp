#include "app.hpp"

#include <algorithm>
#include <string>

namespace query {

bool matches(const Session &session, const std::string &skill, int floor) {
    if (session.skill != skill) {
        return false;
    }
    if (session.priority < floor) {
        return false;
    }
    return true;
}

std::vector<Session> orderRows(std::vector<Session> rows) {
    std::sort(rows.begin(), rows.end(), [](const Session &a, const Session &b) {
        if (a.priority != b.priority) {
            return a.priority > b.priority;
        }
        if (a.minutes != b.minutes) {
            return a.minutes < b.minutes;
        }
        return a.sid < b.sid;
    });
    return rows;
}

std::string formatRow(const Session &session) {
    return "ROW " + session.sid + " " + session.skill + " " +
           std::to_string(session.minutes) + " " + std::to_string(session.logged) + " " +
           std::to_string(session.priority);
}

std::vector<std::string> runQuery(Store &store, const Command &cmd) {
    std::vector<Session> hits;
    std::vector<Session> candidates = store.forSkill(cmd.skill);
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (matches(candidates[i], cmd.skill, cmd.value)) {
            hits.push_back(candidates[i]);
        }
    }
    std::vector<Session> ordered = orderRows(hits);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(ordered.size()));
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        lines.push_back(formatRow(ordered[i]));
    }
    return lines;
}

}
