#include "app.hpp"

const int RATING_GOAL = 300;
const int RATING_ASSIST = 200;
const int RATING_SHOT = 50;

Stats aggregate(Store &st, const std::string &tid) {
    std::vector<Game *> games = st.games_of(tid);
    Stats stats;
    stats.games = static_cast<int>(games.size());
    stats.goals = 0;
    stats.assists = 0;
    stats.shots = 0;
    stats.mean_poss = 0;
    stats.rating = 0;
    stats.best = "-";
    if (games.empty()) {
        return stats;
    }
    int total_goals = 0;
    int total_assists = 0;
    int total_shots = 0;
    int total_poss = 0;
    for (std::size_t i = 0; i < games.size(); i += 1) {
        total_goals += games[i]->goals;
        total_assists += games[i]->assists;
        total_shots += games[i]->shots;
        total_poss += games[i]->poss;
    }
    int mean_goals = total_goals / stats.games;
    int mean_assists = total_assists / stats.games;
    int mean_shots = total_shots / stats.games;
    stats.mean_poss = total_poss / stats.games;
    stats.rating = mean_goals * RATING_GOAL + mean_assists * RATING_ASSIST;
    stats.rating += mean_shots * RATING_SHOT + stats.mean_poss / 100;
    std::vector<Game *> ordered = sort_by_gid(games);
    Game *best = ordered[0];
    for (std::size_t i = 1; i < ordered.size(); i += 1) {
        Game *game = ordered[i];
        int left[4] = {game->goals, game->assists, game->shots, game->poss};
        int right[4] = {best->goals, best->assists, best->shots, best->poss};
        bool greater = false;
        for (int key = 0; key < 4; key += 1) {
            if (left[key] > right[key]) {
                greater = true;
                break;
            }
            if (left[key] < right[key]) {
                break;
            }
        }
        if (greater) {
            best = game;
        }
    }
    stats.goals = total_goals;
    stats.assists = total_assists;
    stats.shots = total_shots;
    stats.best = best->gid;
    return stats;
}

std::string stats_line(const std::string &tid, const Stats &stats) {
    std::string line = "STATS " + tid + " games=" + std::to_string(stats.games);
    line += " goals=" + std::to_string(stats.goals) + " assists=" + std::to_string(stats.assists);
    line += " shots=" + std::to_string(stats.shots) + " poss=" + std::to_string(stats.mean_poss);
    line += " rating=" + std::to_string(stats.rating) + " best=" + stats.best;
    return line;
}

std::string compare_verdict(const Stats &left, const Stats &right) {
    if (left.rating > right.rating) {
        return "A";
    }
    if (left.rating < right.rating) {
        return "B";
    }
    if (left.goals > right.goals) {
        return "A";
    }
    if (left.goals < right.goals) {
        return "B";
    }
    if (left.mean_poss > right.mean_poss) {
        return "A";
    }
    if (left.mean_poss < right.mean_poss) {
        return "B";
    }
    return "TIE";
}

std::vector<std::string> cmd_stats(Store &st, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1 && args.size() != 2) {
        lines.push_back("ERR USAGE");
        return lines;
    }
    for (std::size_t i = 0; i < args.size(); i += 1) {
        if (!valid_id(args[i])) {
            lines.push_back("ERR BAD_ID");
            return lines;
        }
    }
    for (std::size_t i = 0; i < args.size(); i += 1) {
        if (st.find_team(args[i]) == nullptr) {
            lines.push_back("ERR NO_TEAM");
            return lines;
        }
    }
    Stats left = aggregate(st, args[0]);
    lines.push_back(stats_line(args[0], left));
    if (args.size() == 1) {
        return lines;
    }
    Stats right = aggregate(st, args[1]);
    lines.push_back(stats_line(args[1], right));
    std::string line = "CMP " + args[0] + " " + args[1];
    line += " rating_diff=" + std::to_string(left.rating - right.rating);
    line += " goals_diff=" + std::to_string(left.goals - right.goals);
    line += " poss_diff=" + std::to_string(left.mean_poss - right.mean_poss);
    line += " verdict=" + compare_verdict(left, right);
    lines.push_back(line);
    return lines;
}
