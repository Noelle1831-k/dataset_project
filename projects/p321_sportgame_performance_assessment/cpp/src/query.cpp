#include "app.hpp"

Summary athleteSummary(Store &store, const Athlete &athlete) {
    Summary row;
    row.athId = athlete.athId;
    row.name = athlete.name;
    std::vector<PerformanceRecord> recs = store.athleteRecords(athlete.athId);
    long long total = 0;
    int goals = 0;
    for (std::size_t idx = 0; idx < recs.size(); ++idx) {
        total += scoreOf(recs[idx].goals, recs[idx].assists, recs[idx].minutes, recs[idx].shots);
        goals += recs[idx].goals;
    }
    row.total = total;
    row.goals = goals;
    row.records = static_cast<int>(recs.size());
    return row;
}

std::vector<Summary> candidates(Store &store, long long minTotal) {
    std::vector<Summary> rows;
    std::vector<Athlete> roster = store.athletesOfSport(store.sport);
    for (std::size_t idx = 0; idx < roster.size(); ++idx) {
        Summary row = athleteSummary(store, roster[idx]);
        if (row.total >= minTotal) {
            rows.push_back(row);
        }
    }
    return rows;
}

std::vector<PerformanceRecord> recordsOfSport(Store &store) {
    std::vector<PerformanceRecord> picked;
    for (std::size_t idx = 0; idx < store.order.size(); ++idx) {
        PerformanceRecord *rec = store.findRecord(store.order[idx]);
        if (rec == NULL) {
            continue;
        }
        Athlete *owner = store.findAthlete(rec->athId);
        if (owner == NULL) {
            continue;
        }
        if (owner->sport == store.sport) {
            picked.push_back(*rec);
        }
    }
    return picked;
}
