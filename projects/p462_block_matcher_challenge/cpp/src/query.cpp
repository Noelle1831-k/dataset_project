#include "app.hpp"

using namespace std;

string boundsError(const Game &game, int r, int c) {
    if (r < 0 || r >= game.rows || c < 0 || c >= game.cols) {
        return "ERR BOUNDS";
    }
    return "";
}

string cellQuery(const Game &game, int r, int c) {
    string error = boundsError(game, r, c);
    if (!error.empty()) {
        return error;
    }
    int color = getCell(game, r, c);
    return "CELL " + to_string(r) + " " + to_string(c) + " " +
        to_string(color);
}

string stateQuery(const Game &game) {
    ostringstream out;
    out << "STATE rows=" << game.rows << " cols=" << game.cols
        << " moves=" << game.moves << " level=" << game.level
        << " score=" << game.score << " cleared=" << game.totalCleared
        << " target=" << game.target << " maxcombo=" << game.maxCombo
        << " status=" << statusText(game);
    return out.str();
}
