#include "common.hpp"

namespace engine {

i64 mean_bp(i64 total, i64 count) {
    if (count == 0) {
        return 0;
    }
    return (total * 10000) / count;
}

i64 lower_median(const std::vector<i64> &sorted_values) {
    if (sorted_values.empty()) {
        return 0;
    }
    const std::size_t index = (sorted_values.size() - 1) / 2;
    return sorted_values[index];
}

std::string event_line(Registry &reg, const Event &ev) {
    const i64 roster = static_cast<i64>(reg.teams_of(ev.eid).size());
    const i64 crew = static_cast<i64>(reg.refs_of(ev.eid).size());
    const i64 fixtures = static_cast<i64>(reg.fixtures_of(ev.eid).size());
    const i64 finals = reg.final_count(ev.eid);
    const std::string status = event_status(roster, ev.capacity, finals);
    return "OK REPORT kind=event id=" + ev.eid + " sport=" + ev.sport +
           " capacity=" + std::to_string(ev.capacity) + " fee=" + std::to_string(ev.fee) +
           " teams=" + std::to_string(roster) + " refs=" + std::to_string(crew) +
           " fixtures=" + std::to_string(fixtures) + " final=" + std::to_string(finals) +
           " goals=" + std::to_string(reg.goals_of(ev.eid)) + " status=" + status;
}

std::string stats_line(Registry &reg) {
    std::vector<i64> totals;
    for (const Fixture &fx : reg.fixtures) {
        if (fx.status == FIX_FINAL) {
            totals.push_back(fx.home_score + fx.away_score);
        }
    }
    std::sort(totals.begin(), totals.end());
    i64 goals = 0;
    for (i64 value : totals) {
        goals += value;
    }
    const i64 count = static_cast<i64>(totals.size());
    return "OK REPORT kind=stats events=" + std::to_string(static_cast<i64>(reg.events.size())) +
           " teams=" + std::to_string(static_cast<i64>(reg.teams.size())) +
           " refs=" + std::to_string(static_cast<i64>(reg.refs.size())) +
           " fixtures=" + std::to_string(static_cast<i64>(reg.fixtures.size())) +
           " final=" + std::to_string(count) + " goals=" + std::to_string(goals) +
           " mean_bp=" + std::to_string(mean_bp(goals, count)) +
           " median=" + std::to_string(lower_median(totals)) +
           " max=" + std::to_string(count > 0 ? totals.back() : 0) +
           " min=" + std::to_string(count > 0 ? totals.front() : 0);
}

std::vector<std::string> table_lines(Registry &reg, const Event &ev) {
    const std::vector<const Team *> rows = standings(reg, ev.eid);
    std::vector<std::string> lines;
    lines.push_back("OK REPORT kind=table event=" + ev.eid +
                    " rows=" + std::to_string(static_cast<i64>(rows.size())));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Team *tm = rows[i];
        const i64 diff = tm->goals_for - tm->goals_against;
        lines.push_back("ROW pos=" + std::to_string(static_cast<i64>(i) + 1) +
                        " team=" + tm->tid + " seed=" + std::to_string(tm->seed) +
                        " played=" + std::to_string(tm->played) +
                        " w=" + std::to_string(tm->wins) + " d=" + std::to_string(tm->draws) +
                        " l=" + std::to_string(tm->losses) + " gf=" + std::to_string(tm->goals_for) +
                        " ga=" + std::to_string(tm->goals_against) + " gd=" + std::to_string(diff) +
                        " points=" + std::to_string(tm->points));
    }
    return lines;
}

std::vector<std::string> filter_lines(Registry &reg, const std::string *sport,
                                      const std::string *status) {
    const std::vector<FilterHit> hits = filter_events(reg, sport, status);
    std::vector<std::string> lines;
    lines.push_back("OK REPORT kind=filter n=" + std::to_string(static_cast<i64>(hits.size())));
    for (const FilterHit &hit : hits) {
        const i64 roster = static_cast<i64>(reg.teams_of(hit.event->eid).size());
        const i64 fixtures = static_cast<i64>(reg.fixtures_of(hit.event->eid).size());
        lines.push_back("EV id=" + hit.event->eid + " sport=" + hit.event->sport +
                        " status=" + hit.status + " teams=" + std::to_string(roster) +
                        " fixtures=" + std::to_string(fixtures));
    }
    return lines;
}

std::vector<std::string> top_lines(Registry &reg, const Event &ev, i64 k) {
    const std::vector<const Team *> rows = top_teams(reg, ev.eid, k);
    std::vector<std::string> lines;
    lines.push_back("OK REPORT kind=top event=" + ev.eid +
                    " n=" + std::to_string(static_cast<i64>(rows.size())));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Team *tm = rows[i];
        lines.push_back("RANK r=" + std::to_string(static_cast<i64>(i) + 1) +
                        " team=" + tm->tid + " goals=" + std::to_string(tm->goals_for) +
                        " points=" + std::to_string(tm->points));
    }
    return lines;
}

}  // namespace engine
