#include "app.hpp"

std::string compare_fares(Store &store, const CompareArgs &args, std::vector<RankedRow> &rows) {
    rows.clear();
    if (!valid_id(args.trip_id)) {
        return "ID";
    }
    Trip *trip = find_trip(store, args.trip_id);
    if (trip == nullptr) {
        return "TRIP_NOT_FOUND";
    }
    std::vector<Plan> plans = visible_plans(store, args.mode);
    if (plans.empty()) {
        return "NO_PLANS";
    }
    for (const Plan &plan : plans) {
        RankedRow row;
        row.id = plan.id;
        row.mode = plan.mode;
        row.total = compute_total(plan, *trip);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankedRow &a, const RankedRow &b) {
        if (a.total != b.total) {
            return a.total < b.total;
        }
        return a.id < b.id;
    });
    if (static_cast<int>(rows.size()) > MAX_LIMIT) {
        rows.resize(MAX_LIMIT);
    }
    if (rows.size() > static_cast<std::size_t>(args.limit)) {
        rows.resize(static_cast<std::size_t>(args.limit));
    }
    return "";
}

std::vector<long long> ranks_with_ties(const std::vector<RankedRow> &rows) {
    std::vector<long long> ranks;
    long long last_total = -1;
    long long rank = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (i == 0 || rows[i].total != last_total) {
            rank = static_cast<long long>(i + 1);
            last_total = rows[i].total;
        }
        ranks.push_back(rank);
    }
    return ranks;
}

RankedRow *best_row(std::vector<RankedRow> &rows) {
    if (rows.empty()) {
        return nullptr;
    }
    std::size_t best = 0;
    for (std::size_t i = 1; i < rows.size(); ++i) {
        if (rows[i].total < rows[best].total ||
            (rows[i].total == rows[best].total && rows[i].id < rows[best].id)) {
            best = i;
        }
    }
    return &rows[best];
}
