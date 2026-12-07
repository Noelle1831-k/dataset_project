#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

struct Candidate {
    int score;
    string id;
};

static int player_points(const Game &game, int players) {
    if (game.minp <= players && players <= game.maxp) {
        return 300;
    }
    return 0;
}

static int duration_points(const Game &game, int wanted) {
    int gap = abs_int(game.dur - wanted);
    if (gap <= 15) {
        return 200;
    }
    if (gap <= 45) {
        return 130;
    }
    if (gap <= 90) {
        return 60;
    }
    return 0;
}

static int complexity_points(const Game &game, int wanted) {
    int gap = abs_int(game.cx - wanted);
    if (gap == 0) {
        return 150;
    }
    if (gap == 1) {
        return 90;
    }
    if (gap == 2) {
        return 30;
    }
    return 0;
}

static int theme_points(const Game &game, const string &wanted) {
    if (wanted == "any") {
        return 50;
    }
    if (game.theme == wanted) {
        return 100;
    }
    return 0;
}

int score_game(const Game &game, const Store &store) {
    int total = 0;
    total += player_points(game, store.pref_players);
    total += duration_points(game, store.pref_dur);
    total += complexity_points(game, store.pref_cx);
    total += theme_points(game, store.pref_theme);
    total += game.rating * 2;
    return total;
}

bool eligible(const Game &game, const Store &store) {
    if (!(game.minp <= store.pref_players && store.pref_players <= game.maxp)) {
        return false;
    }
    if (abs_int(game.dur - store.pref_dur) > DURATION_WINDOW) {
        return false;
    }
    if (abs_int(game.cx - store.pref_cx) > COMPLEXITY_WINDOW) {
        return false;
    }
    return true;
}

static bool candidate_before(const Candidate &left, const Candidate &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

vector<string> cmd_rec(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    int limit = 0;
    if (!parse_int_strict(tokens[1], limit)) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    if (limit < MIN_LIMIT || limit > MAX_LIMIT) {
        lines.push_back("ERR BAD_LIMIT");
        return lines;
    }
    vector<Candidate> candidates;
    for (size_t i = 0; i < store.games.size(); i += 1) {
        if (!eligible(store.games[i], store)) {
            continue;
        }
        Candidate candidate;
        candidate.score = score_game(store.games[i], store);
        candidate.id = store.games[i].id;
        candidates.push_back(candidate);
    }
    sort(candidates.begin(), candidates.end(), candidate_before);
    size_t shown = candidates.size();
    if (static_cast<int>(shown) > limit) {
        shown = static_cast<size_t>(limit);
    }
    lines.push_back("REC " + to_string(shown));
    for (size_t i = 0; i < shown; i += 1) {
        lines.push_back(candidates[i].id + " " + to_string(candidates[i].score));
    }
    return lines;
}
