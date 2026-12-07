#include "app.hpp"

using namespace std;

void push_history(App &app) {
    if (static_cast<int>(app.history.size()) >= MAX_HISTORY) {
        app.history.erase(app.history.begin());
    }
    app.history.push_back(app.game);
}

vector<string> run_undo(App &app, const vector<string> &tokens) {
    if (!app.game.inited) {
        return {"ERR NO_INIT"};
    }
    if (tokens.size() != 1 && tokens.size() != 2) {
        return {"ERR BAD_COUNT"};
    }
    int amount = 1;
    if (tokens.size() == 2) {
        if (!parse_int(tokens[1], amount)) {
            return {"ERR BAD_INT"};
        }
        if (!in_range(amount, 1, 1000)) {
            return {"ERR BAD_COUNT"};
        }
    }
    if (amount > static_cast<int>(app.history.size())) {
        return {"ERR NO_UNDO"};
    }
    for (int step = 0; step < amount; step += 1) {
        app.game = app.history.back();
        app.history.pop_back();
    }
    return {"OK UNDO " + to_string(amount) + " turn=" + to_string(app.game.turns)};
}
