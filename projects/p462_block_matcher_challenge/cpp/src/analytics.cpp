#include "app.hpp"

using namespace std;

int averageScore(const Game &game) {
    if (game.validSwaps == 0) {
        return 0;
    }
    return game.score / game.validSwaps;
}

string colorSummary(const Game &game) {
    ostringstream out;
    for (int color = 0; color < static_cast<int>(game.colorCounts.size());
        color += 1) {
        if (color > 0) {
            out << ",";
        }
        out << color << ":" << game.colorCounts[color];
    }
    return out.str();
}

string statsText(const Game &game) {
    int total = game.validSwaps + game.invalidSwaps;
    int average = averageScore(game);
    ostringstream out;
    out << "STATS swaps=" << total << " valid=" << game.validSwaps
        << " invalid=" << game.invalidSwaps
        << " cleared=" << game.totalCleared
        << " maxcombo=" << game.maxCombo
        << " avg=" << average
        << " colors=" << colorSummary(game);
    return out.str();
}
