#include "app.hpp"
using namespace std;

int income_of(const Game &game) {
    int total = 0;
    for (size_t index = 0; index < game.terr.size(); index += 1) {
        if (game.terr[index].owner == 1) {
            total += game.terr[index].value;
        }
    }
    return total;
}

string stats_text(const Game &game) {
    int owned = owned_count(game);
    int neutral = game.n - owned;
    int garrison = 0;
    for (size_t index = 0; index < game.terr.size(); index += 1) {
        garrison += game.terr[index].garrison;
    }
    int values = income_of(game);
    return "STATS owned=" + to_string(owned) + " neutral=" + to_string(neutral) +
           " garrison=" + to_string(garrison) + " gold=" + to_string(game.gold) +
           " value=" + to_string(values) + " income=" + to_string(values) +
           " turn=" + to_string(game.turn);
}

int score_value(const Game &game) {
    int owned = owned_count(game);
    int garrison = owned_sum(game, 0);
    int levels = owned_sum(game, 2);
    return owned * 100 + garrison * 3 + levels * 20 + game.gold / 2;
}

string report_line(const Game &game) {
    return "SCORE " + to_string(score_value(game));
}
