#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct FilterRow {
    Record record;
    Athlete athlete;
};

struct BoardRow {
    string athleteId;
    Aggregate aggregate;
};

Reply searchFail(const string &code) {
    return Reply{false, {"ERR " + code}};
}

bool filterSort(const string &sort) {
    return sort == "goals" || sort == "assists" || sort == "minutes" ||
           sort == "rating" || sort == "rec";
}

bool rankMetric(const string &metric) {
    return metric == "goals" || metric == "assists" || metric == "minutes" ||
           metric == "rating" || metric == "score";
}
} // namespace

Reply engine::runFilter(const Registry &registry, const vector<string> &tokens) {
    Args args;
    if (!parseArgs(tokens, 0, args) ||
        !exactKeys(args, {"sport", "min_goals", "sort", "limit"})) {
        return searchFail("SYNTAX");
    }
    string sport = args.at("sport");
    if (sport != "ANY" && !validSport(sport)) {
        return searchFail("ARG");
    }
    i64 minGoals = 0;
    i64 limit = 0;
    if (!intKey(args, "min_goals", minGoals) || !intKey(args, "limit", limit)) {
        return searchFail("ARG");
    }
    if (minGoals < 0 || minGoals > 20 || limit < 1 || limit > 50) {
        return searchFail("BOUNDS");
    }
    if (!filterSort(args.at("sort"))) {
        return searchFail("ARG");
    }
    vector<FilterRow> rows;
    for (const Record &record : registry.allRecords()) {
        const Athlete *athlete = registry.getAthlete(record.athlete);
        if (athlete == nullptr || record.goals < minGoals) {
            continue;
        }
        if (sport != "ANY" && athlete->sport != sport) {
            continue;
        }
        rows.push_back(FilterRow{record, *athlete});
    }
    string sortKey = args.at("sort");
    sort(rows.begin(), rows.end(), [&sortKey](const FilterRow &left, const FilterRow &right) {
        i64 leftValue = recordMetric(left.record, sortKey);
        i64 rightValue = recordMetric(right.record, sortKey);
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        return left.record.rec < right.record.rec;
    });
    size_t count = static_cast<size_t>(limit);
    if (rows.size() < count) {
        count = rows.size();
    }
    vector<string> lines{"OK FILTER count=" + to_string(count)};
    for (size_t index = 0; index < count; ++index) {
        const FilterRow &row = rows[index];
        lines.push_back("ROW rec=R" + to_string(row.record.rec) + " athlete=" +
                        row.record.athlete + " match=" + row.record.match + " sport=" +
                        row.athlete.sport + " goals=" + to_string(row.record.goals) +
                        " assists=" + to_string(row.record.assists) + " minutes=" +
                        to_string(row.record.minutes) + " rating=" + to_string(row.record.rating));
    }
    return Reply{true, lines};
}

Reply engine::runLeaderboard(const Registry &registry, const vector<string> &tokens) {
    Args args;
    if (!parseArgs(tokens, 0, args) ||
        !exactKeys(args, {"sport", "metric", "top"})) {
        return searchFail("SYNTAX");
    }
    if (!validSport(args.at("sport"))) {
        return searchFail("ARG");
    }
    if (!rankMetric(args.at("metric"))) {
        return searchFail("ARG");
    }
    i64 top = 0;
    if (!intKey(args, "top", top)) {
        return searchFail("ARG");
    }
    if (top < 1 || top > 50) {
        return searchFail("BOUNDS");
    }
    string sport = args.at("sport");
    vector<BoardRow> entries;
    for (const Athlete &athlete : registry.allAthletes()) {
        if (athlete.sport != sport) {
            continue;
        }
        Aggregate aggregate = registry.aggregate(athlete.athlete);
        if (aggregate.games < 1) {
            continue;
        }
        entries.push_back(BoardRow{athlete.athlete, aggregate});
    }
    string metric = args.at("metric");
    sort(entries.begin(), entries.end(), [&metric](const BoardRow &left, const BoardRow &right) {
        i64 leftValue = metric == "goals" ? left.aggregate.goals :
            metric == "assists" ? left.aggregate.assists :
            metric == "minutes" ? left.aggregate.minutes :
            metric == "rating" ? left.aggregate.rating : left.aggregate.score;
        i64 rightValue = metric == "goals" ? right.aggregate.goals :
            metric == "assists" ? right.aggregate.assists :
            metric == "minutes" ? right.aggregate.minutes :
            metric == "rating" ? right.aggregate.rating : right.aggregate.score;
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        return left.athleteId < right.athleteId;
    });
    size_t count = static_cast<size_t>(top);
    if (entries.size() < count) {
        count = entries.size();
    }
    vector<string> lines{"OK LEADERBOARD count=" + to_string(count)};
    for (size_t index = 0; index < count; ++index) {
        const BoardRow &row = entries[index];
        lines.push_back("RANK place=" + to_string(index + 1) + " athlete=" + row.athleteId +
                        " games=" + to_string(row.aggregate.games) + " goals=" +
                        to_string(row.aggregate.goals) + " assists=" +
                        to_string(row.aggregate.assists) + " minutes=" +
                        to_string(row.aggregate.minutes) + " rating=" +
                        to_string(row.aggregate.rating) + " score=" +
                        to_string(row.aggregate.score));
    }
    return Reply{true, lines};
}
