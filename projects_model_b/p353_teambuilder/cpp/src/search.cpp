#include "common.hpp"

using namespace std;
using namespace engine;

struct FilterQuery {
    string team;
    string role;
    i64 min_skill;
    string sort_key;
    string order;
    i64 limit;
};

static FilterQuery parse_filter(const map<string, string>& args) {
    ensure_keys(args, {"team", "role", "min_skill", "sort", "order", "limit"});
    FilterQuery query;
    query.team = decode_ident(args, "team", false, "");
    query.role = decode_choice(args, "role", {"guard", "wing", "post"}, false, "");
    query.min_skill = decode_int(args, "min_skill", false, 0, 0, 100);
    query.sort_key = decode_choice(args, "sort", {"skill", "stamina", "salary", "id"},
                                   false, "skill");
    query.order = decode_choice(args, "order", {"asc", "desc"}, false, "desc");
    query.limit = decode_int(args, "limit", false, 10, 1, 100);
    return query;
}

static int compare_athletes(const Athlete& left, const Athlete& right,
                            const string& sort_key, const string& order) {
    int primary = 0;
    if (sort_key == "id") {
        primary = left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
    } else {
        i64 a = sort_key == "stamina" ? left.stamina :
                sort_key == "salary" ? left.salary : left.skill;
        i64 b = sort_key == "stamina" ? right.stamina :
                sort_key == "salary" ? right.salary : right.skill;
        primary = a < b ? -1 : a > b ? 1 : 0;
    }
    if (order == "desc") {
        primary = -primary;
    }
    if (primary != 0) {
        return primary;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

vector<string> engine::filter_athletes(Registry& registry,
                                       const map<string, string>& args) {
    FilterQuery query = parse_filter(args);
    if (!query.team.empty() && registry.team(query.team) == nullptr) {
        throw EngineError(Status::NotFound);
    }
    vector<Athlete> matches;
    for (const Athlete& athlete : registry.all_athletes()) {
        if (!query.team.empty() && athlete.team != query.team) {
            continue;
        }
        if (!query.role.empty() && athlete.role != query.role) {
            continue;
        }
        if (athlete.skill < query.min_skill) {
            continue;
        }
        matches.push_back(athlete);
    }
    sort(matches.begin(), matches.end(), [&](const Athlete& left, const Athlete& right) {
        return compare_athletes(left, right, query.sort_key, query.order) < 0;
    });
    if (matches.size() > static_cast<size_t>(query.limit)) {
        matches.resize(static_cast<size_t>(query.limit));
    }
    vector<i64> skills;
    for (const Athlete& athlete : matches) {
        skills.push_back(athlete.skill);
    }
    vector<string> lines;
    lines.push_back(format_filter_header(calculate_statistics(skills)));
    for (const Athlete& athlete : matches) {
        lines.push_back(format_athlete_row(athlete));
    }
    return lines;
}

static i64 metric_value(Registry& registry, const Team& team, const string& metric) {
    if (metric == "rating") {
        return team_rating(registry.roster(team));
    }
    if (metric == "wins") {
        return team.wins;
    }
    if (metric == "budget") {
        return team.budget;
    }
    return static_cast<i64>(team.roster.size());
}

vector<string> engine::leaderboard(Registry& registry,
                                   const map<string, string>& args) {
    ensure_keys(args, {"metric", "order", "limit"});
    string metric = decode_choice(args, "metric", {"rating", "wins", "budget", "roster"});
    string order = decode_choice(args, "order", {"asc", "desc"}, false, "desc");
    i64 limit = decode_int(args, "limit", false, 10, 1, 100);
    vector<pair<Team, i64>> entries;
    for (const Team& team : registry.all_teams()) {
        entries.emplace_back(team, metric_value(registry, team, metric));
    }
    sort(entries.begin(), entries.end(), [&](const pair<Team, i64>& left,
                                             const pair<Team, i64>& right) {
        int primary = left.second < right.second ? -1 :
                      left.second > right.second ? 1 : 0;
        if (order == "desc") {
            primary = -primary;
        }
        if (primary != 0) {
            return primary < 0;
        }
        return left.first.id < right.first.id;
    });
    if (entries.size() > static_cast<size_t>(limit)) {
        entries.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    lines.push_back(format_rank_header(metric, entries.size()));
    for (size_t index = 0; index < entries.size(); ++index) {
        lines.push_back(format_rank_row(index + 1, entries[index].first.id,
                                        entries[index].second));
    }
    return lines;
}
