#include "common.hpp"

using namespace std;
using namespace engine;

LeaderboardQuery engine::parse_leaderboard(const Fields &fields) {
    require_fields(fields, {"metric", "top"});
    reject_unknown(fields, {"metric", "top", "sport", "min_games"});
    LeaderboardQuery query;
    query.metric = fields.at("metric");
    if (find(METRICS.begin(), METRICS.end(), query.metric) == METRICS.end()) {
        throw Error{Status::BadArg, "metric=" + query.metric};
    }
    query.top = parse_int(fields.at("top"), 1, 50, "top");
    if (fields.count("sport") != 0) {
        query.has_sport = true;
        query.sport = fields.at("sport");
        if (find(SPORTS.begin(), SPORTS.end(), query.sport) == SPORTS.end()) {
            throw Error{Status::BadArg, "sport=" + query.sport};
        }
    }
    if (fields.count("min_games") != 0) {
        query.min_games = parse_int(fields.at("min_games"), 0, 1000, "min_games");
    }
    return query;
}

ReportQuery engine::parse_report(const Fields &fields) {
    ReportQuery query;
    if (fields.count("id") != 0) {
        reject_unknown(fields, {"id"});
        query.player_report = true;
        query.id = ident(fields.at("id"), "id", 16);
        return query;
    }
    require_fields(fields, {"scope"});
    reject_unknown(fields, {"scope", "sport", "min_games"});
    if (fields.at("scope") != "summary") {
        throw Error{Status::BadArg, "scope=" + fields.at("scope")};
    }
    if (fields.count("sport") != 0) {
        query.has_sport = true;
        query.sport = fields.at("sport");
        if (find(SPORTS.begin(), SPORTS.end(), query.sport) == SPORTS.end()) {
            throw Error{Status::BadArg, "sport=" + query.sport};
        }
    }
    if (fields.count("min_games") != 0) {
        query.min_games = parse_int(fields.at("min_games"), 0, 1000, "min_games");
    }
    return query;
}

vector<const Player *> engine::filter_players(const Registry &registry, bool has_sport,
                                               const string &sport, i64 min_games) {
    vector<const Player *> selected;
    for (const Player *player : registry.list()) {
        if (has_sport && player->sport != sport) {
            continue;
        }
        if (player->games < min_games) {
            continue;
        }
        selected.push_back(player);
    }
    return selected;
}

vector<const Player *> engine::rank_players(vector<const Player *> players,
                                             const string &metric_name, i64 top) {
    sort(players.begin(), players.end(), [&metric_name](const Player *left, const Player *right) {
        const i64 left_value = left->metric(metric_name);
        const i64 right_value = right->metric(metric_name);
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left->player_id < right->player_id;
    });
    if (static_cast<i64>(players.size()) > top) {
        players.resize(static_cast<size_t>(top));
    }
    return players;
}
