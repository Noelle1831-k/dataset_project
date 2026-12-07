#include "app.hpp"

void history_record(Game &game, const Snapshot *saved) {
    Snapshot copy = saved == nullptr ? snapshot_game(game) : *saved;
    if (game.history.count == 64) {
        for (int index = 1; index < 64; ++index) {
            game.history.items[index - 1] = game.history.items[index];
        }
        game.history.count -= 1;
    }
    game.history.items[game.history.count] = copy;
    game.history.count += 1;
}

bool history_undo(Game &game, Snapshot &restored) {
    if (game.history.count == 0) {
        return false;
    }
    game.history.count -= 1;
    restored = game.history.items[game.history.count];
    restore_game(game, restored);
    return true;
}

bool can_undo(const Game &game) {
    return game.history.count > 0;
}
