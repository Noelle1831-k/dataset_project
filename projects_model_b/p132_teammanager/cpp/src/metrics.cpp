#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::summarize(const vector<Player> &players) {
    Summary summary;
    if (players.empty()) {
        return summary;
    }
    i64 totalRating = 0;
    i64 totalForm = 0;
    i64 totalWage = 0;
    vector<i64> ratings;
    for (const Player &player : players) {
        totalRating += player.rating;
        totalForm += player.form;
        totalWage += player.wage;
        ratings.push_back(player.rating);
    }
    sort(ratings.begin(), ratings.end());
    const i64 count = static_cast<i64>(players.size());
    const i64 middle = count / 2;
    summary.count = count;
    summary.wage = totalWage;
    summary.avgRating = totalRating / count;
    summary.medianRating = count % 2 == 1
        ? ratings[static_cast<size_t>(middle)]
        : (ratings[static_cast<size_t>(middle - 1)] +
           ratings[static_cast<size_t>(middle)]) / 2;
    summary.maxRating = ratings.back();
    summary.minRating = ratings.front();
    summary.avgForm = totalForm / count;
    return summary;
}

static Status build_summary(const GameState &state, const Command &command,
                            vector<string> &lines) {
    if (!command.only({"scope"})) {
        return Status::BadArg;
    }
    vector<Player> players;
    for (const auto &entry : state.players) {
        players.push_back(entry.second);
    }
    const Summary summary = summarize(players);
    lines.push_back("OK REPORT scope=summary players=" +
                    to_string(summary.count) + " wage=" +
                    to_string(summary.wage) + " avg_rating=" +
                    to_string(summary.avgRating) + " median_rating=" +
                    to_string(summary.medianRating) + " max_rating=" +
                    to_string(summary.maxRating) + " min_rating=" +
                    to_string(summary.minRating) + " avg_form=" +
                    to_string(summary.avgForm) + " points=" +
                    to_string(state.points) + " tick=" + to_string(state.tick) +
                    " wins=" + to_string(state.wins) + " draws=" +
                    to_string(state.draws) + " losses=" + to_string(state.losses) +
                    " budget=" + to_string(state.budget));
    return Status::Ok;
}

static Status build_squad(const GameState &state, const Command &command,
                          vector<string> &lines) {
    if (!command.only({"scope", "role", "min_rating", "sort", "order",
                       "limit"})) {
        return Status::BadArg;
    }
    string role;
    if (command.has("role") &&
        !choose(command.get("role"), {"GK", "DEF", "MID", "FWD"}, role)) {
        return Status::BadArg;
    }
    i64 minimum = 0;
    if (command.has("min_rating")) {
        if (!parse_integer(command.get("min_rating"), minimum) ||
            !in_range(minimum, 0, 100)) {
            return Status::BadArg;
        }
    }
    const string sortField = lower_text(command.get("sort", "id"));
    if (sortField != "id" && sortField != "rating" &&
        sortField != "wage" && sortField != "form") {
        return Status::BadArg;
    }
    const string order = lower_text(command.get("order", "asc"));
    if (order != "asc" && order != "desc") {
        return Status::BadArg;
    }
    i64 limit = 0;
    if (!parse_integer(command.get("limit", "50"), limit) ||
        !in_range(limit, 1, 50)) {
        return Status::BadArg;
    }
    vector<Player> players;
    for (const auto &entry : state.players) {
        players.push_back(entry.second);
    }
    vector<Player> selected = filter_players(players, role, minimum);
    selected = sort_players(selected, sortField, order);
    if (static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    lines.push_back("OK REPORT scope=squad count=" +
                    to_string(selected.size()));
    for (const Player &player : selected) {
        lines.push_back("PLAYER id=" + player.id + " role=" + player.role +
                        " rating=" + to_string(player.rating) + " form=" +
                        to_string(player.form) + " wage=" +
                        to_string(player.wage));
    }
    return Status::Ok;
}

static Status build_leaders(const GameState &state, const Command &command,
                            vector<string> &lines) {
    if (!command.only({"scope", "limit"})) {
        return Status::BadArg;
    }
    i64 limit = 0;
    if (!parse_integer(command.get("limit", "3"), limit) ||
        !in_range(limit, 1, 20)) {
        return Status::BadArg;
    }
    vector<Player> players;
    for (const auto &entry : state.players) {
        players.push_back(entry.second);
    }
    if (players.empty()) {
        return Status::Empty;
    }
    const vector<Player> chosen = top_players(players, limit);
    lines.push_back("OK REPORT scope=leaders count=" +
                    to_string(chosen.size()));
    i64 rank = 1;
    for (const Player &player : chosen) {
        lines.push_back("RANK rank=" + to_string(rank) + " id=" + player.id +
                        " rating=" + to_string(player.rating) + " form=" +
                        to_string(player.form));
        rank += 1;
    }
    return Status::Ok;
}

Status engine::build_report(const GameState &state, const Command &command,
                            vector<string> &lines) {
    if (!command.require({"scope"})) {
        return Status::BadArg;
    }
    const string scope = upper_text(command.get("scope"));
    if (scope == "SUMMARY") {
        return build_summary(state, command, lines);
    }
    if (scope == "SQUAD") {
        return build_squad(state, command, lines);
    }
    if (scope == "LEADERS") {
        return build_leaders(state, command, lines);
    }
    return Status::BadArg;
}
