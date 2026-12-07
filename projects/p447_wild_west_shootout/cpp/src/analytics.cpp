#include "app.hpp"

using namespace std;

int averageHp(const Game &game) {
    vector<const Fighter *> alive = living(game);
    if (alive.empty()) {
        return 0;
    }
    return totalHp(game) / static_cast<int>(alive.size());
}

int topScore(const Game &game) {
    int best = 0;
    bool first = true;
    vector<const Fighter *> alive = living(game);
    for (size_t index = 0; index < alive.size(); index += 1) {
        int score = alive[index]->score;
        if (first || score > best) {
            best = score;
            first = false;
        }
    }
    return best;
}

string statsLine(const Game &game) {
    vector<const Fighter *> alive = living(game);
    RoleCounts counts = roleCounts(game);
    string output = "STATS " + to_string(alive.size()) + " " + to_string(counts.cowboys);
    output += " " + to_string(counts.outlaws) + " " + to_string(counts.civilians);
    output += " " + to_string(game.shots) + " " + to_string(game.hits) + " " + to_string(game.misses);
    output += " " + to_string(game.kills) + " " + to_string(game.civilianHits);
    output += " " + to_string(averageHp(game)) + " " + to_string(topScore(game));
    return output;
}
