#include "app.hpp"

static const int PLAN_STEPS[6] = {-3, -2, -1, 1, 2, 3};

int candidate_score(const GameState &state, const Player &player, int step, bool &feasible) {
    int magnitude = step < 0 ? -step : step;
    int cost = magnitude * 2;
    if (cost > player.res) {
        feasible = false;
        return 0;
    }
    int raw = player.pos + step;
    int target = clamp_int(raw, 0, state.n - 1);
    int score = cell_at(state, target) * 10 - cost * 3;
    if (target == state.n - 1) {
        score += 6;
    }
    if (target != raw) {
        score -= 4;
    }
    feasible = true;
    return score;
}

static bool better_step(int step, int score, int best_step, int best_score, bool has_best) {
    if (!has_best) {
        return true;
    }
    if (score != best_score) {
        return score > best_score;
    }
    int magnitude = step < 0 ? -step : step;
    int best_magnitude = best_step < 0 ? -best_step : best_step;
    if (magnitude != best_magnitude) {
        return magnitude < best_magnitude;
    }
    return step < best_step;
}

static void best_move(const GameState &state, const Player &player, int &best_step, int &best_score) {
    best_step = 0;
    best_score = 0;
    bool has_best = false;
    for (int index = 0; index < 6; ++index) {
        bool feasible = false;
        int score = candidate_score(state, player, PLAN_STEPS[index], feasible);
        if (!feasible) {
            continue;
        }
        if (better_step(PLAN_STEPS[index], score, best_step, best_score, has_best)) {
            best_step = PLAN_STEPS[index];
            best_score = score;
            has_best = true;
        }
    }
}

Lines cmd_eval(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    std::vector<std::string> ids = sorted_ids(state);
    if (ids.empty()) {
        out.push_back("EVAL NONE");
        return out;
    }
    for (std::size_t index = 0; index < ids.size(); ++index) {
        Player *player = get_player(state, ids[index]);
        int step = 0;
        int score = 0;
        best_move(state, *player, step, score);
        if (step == 0) {
            out.push_back("BEST " + ids[index] + " NONE 0");
        } else {
            out.push_back("BEST " + ids[index] + " " + std::to_string(step) + " " +
                          std::to_string(score));
        }
    }
    return out;
}

static bool rank_less(const Player &left, const Player &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.res != right.res) {
        return left.res > right.res;
    }
    return left.id < right.id;
}

Lines cmd_rank(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    std::vector<Player> rows = active_players(state);
    if (rows.empty()) {
        out.push_back("RANK NONE");
        return out;
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    for (std::size_t index = 0; index < rows.size(); ++index) {
        out.push_back("RANK " + rows[index].id + " " + std::to_string(rows[index].score) +
                      " " + std::to_string(rows[index].res));
    }
    return out;
}
