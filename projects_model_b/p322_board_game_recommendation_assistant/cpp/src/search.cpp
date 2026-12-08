#include "common.hpp"

using namespace std;

namespace engine {
bool eligible(const Game& game, const Preferences& pref) {
    return game.min_players <= pref.players && pref.players <= game.max_players
        && game.minutes <= pref.minutes;
}

int theme_affinity(const Game& game, const Preferences& pref) {
    if (pref.themes.empty()) return 1000;
    int hits = 0;
    for (const string& theme : pref.themes) {
        if (find(game.themes.begin(), game.themes.end(), theme) != game.themes.end()) ++hits;
    }
    return min(1500, 500 * hits);
}

int score_game(const Game& game, const Preferences& pref) {
    int shorter = min(pref.minutes, game.minutes);
    int longer = max(pref.minutes, game.minutes);
    int duration_fit = static_cast<int>((2500LL * shorter) / longer);
    int complexity_fit = 2000 - 300 * abs(game.complexity - pref.complexity);
    int theme_fit = theme_affinity(game, pref);
    int total = 2000 + duration_fit + complexity_fit + theme_fit + 20 * game.rating;
    return min(10000, total);
}

vector<ScoredGame> rank_games(const vector<Game>& games, const Preferences& pref, int top) {
    vector<ScoredGame> scored;
    for (const Game& game : games) {
        if (eligible(game, pref)) scored.push_back(ScoredGame{game, score_game(game, pref)});
    }
    sort(scored.begin(), scored.end(), [](const ScoredGame& left, const ScoredGame& right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.game.rating != right.game.rating) return left.game.rating > right.game.rating;
        if (left.game.name != right.game.name) return left.game.name < right.game.name;
        return left.game.id < right.game.id;
    });
    size_t keep = min(static_cast<size_t>(top), scored.size());
    scored.resize(keep);
    return scored;
}
}
