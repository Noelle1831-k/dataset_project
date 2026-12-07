#include "common.hpp"

namespace engine {

std::vector<const Team *> standings(Registry &reg, const std::string &eid) {
    std::vector<const Team *> rows;
    for (const Team &tm : reg.teams) {
        if (tm.event == eid) {
            rows.push_back(&tm);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Team *left, const Team *right) {
        if (left->points != right->points) {
            return left->points > right->points;
        }
        const i64 left_diff = left->goals_for - left->goals_against;
        const i64 right_diff = right->goals_for - right->goals_against;
        if (left_diff != right_diff) {
            return left_diff > right_diff;
        }
        if (left->goals_for != right->goals_for) {
            return left->goals_for > right->goals_for;
        }
        if (left->seed != right->seed) {
            return left->seed < right->seed;
        }
        return left->tid < right->tid;
    });
    return rows;
}

std::vector<const Team *> top_teams(Registry &reg, const std::string &eid, i64 k) {
    std::vector<const Team *> rows;
    for (const Team &tm : reg.teams) {
        if (tm.event == eid) {
            rows.push_back(&tm);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Team *left, const Team *right) {
        if (left->goals_for != right->goals_for) {
            return left->goals_for > right->goals_for;
        }
        if (left->points != right->points) {
            return left->points > right->points;
        }
        if (left->seed != right->seed) {
            return left->seed < right->seed;
        }
        return left->tid < right->tid;
    });
    const i64 limit = std::min(k, static_cast<i64>(rows.size()));
    rows.resize(static_cast<std::size_t>(limit));
    return rows;
}

std::vector<FilterHit> filter_events(Registry &reg, const std::string *sport,
                                     const std::string *status) {
    std::vector<FilterHit> hits;
    for (const Event &ev : reg.events) {
        const i64 roster = static_cast<i64>(reg.teams_of(ev.eid).size());
        const std::string state = event_status(roster, ev.capacity, reg.final_count(ev.eid));
        if (sport != nullptr && ev.sport != *sport) {
            continue;
        }
        if (status != nullptr && state != *status) {
            continue;
        }
        FilterHit hit;
        hit.event = &ev;
        hit.status = state;
        hits.push_back(hit);
    }
    std::sort(hits.begin(), hits.end(), [](const FilterHit &left, const FilterHit &right) {
        return left.event->eid < right.event->eid;
    });
    return hits;
}

}  // namespace engine
