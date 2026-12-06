#include "app.hpp"

#include <algorithm>

using namespace std;

bool rank_less(const Player &left, const Player &right) {
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.vp != right.vp) {
        return left.vp > right.vp;
    }
    return numeric_key(left) < numeric_key(right);
}

static bool pointer_less(const Player *left, const Player *right) {
    return rank_less(*left, *right);
}

vector<const Player *> ranked_players(const Game &game) {
    vector<const Player *> ordered;
    for (size_t index = 0; index < game.players.size(); index += 1) {
        ordered.push_back(&game.players[index]);
    }
    sort(ordered.begin(), ordered.end(), pointer_less);
    return ordered;
}

vector<string> cmd_state(Game &game, const vector<string> &tokens) {
    (void)tokens;
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    vector<const Player *> ordered = ranked_players(game);
    lines.push_back("STATE " + to_string(ordered.size()));
    for (size_t index = 0; index < ordered.size(); index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " " + ordered[index]->pid +
                        " " + to_string(score_of(*ordered[index])));
    }
    return lines;
}
