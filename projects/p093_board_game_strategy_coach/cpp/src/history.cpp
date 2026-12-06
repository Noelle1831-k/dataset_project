#include "app.hpp"

using namespace std;

size_t history_depth(const Game &game) {
    return game.history.size();
}

bool replay_one(Game &game, UndoEntry &out) {
    if (game.history.empty()) {
        return false;
    }
    out = game.history.back();
    game.history.pop_back();
    Player *player = game.find(out.pid);
    if (player == NULL) {
        return true;
    }
    player->coins = out.coins;
    player->wood = out.wood;
    player->stone = out.stone;
    player->vp = out.vp;
    return true;
}

vector<string> cmd_undo(Game &game, const vector<string> &tokens) {
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (!arity(tokens, 2)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int steps = 0;
    if (!parse_int(tokens[1], 1, 100, steps)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (game.history.empty()) {
        lines.push_back("ERR NO_HISTORY");
        return lines;
    }
    int done = 0;
    while (done < steps) {
        UndoEntry entry;
        bool popped = replay_one(game, entry);
        if (!popped) {
            break;
        }
        done += 1;
        game.undos += 1;
    }
    lines.push_back("OK UNDO " + to_string(done));
    return lines;
}

void stack_kind_count(const Game &game, int &set_count, int &move_count) {
    set_count = 0;
    move_count = 0;
    for (size_t index = 0; index < game.history.size(); index += 1) {
        if (game.history[index].kind == "set") {
            set_count += 1;
        } else if (game.history[index].kind == "move") {
            move_count += 1;
        }
    }
}
