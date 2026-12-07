#include "app.hpp"

void push_snapshot(Game &game)
{
    game.undo.push_back(game.cur);
    if (static_cast<int>(game.undo.size()) > MAX_UNDO) {
        game.undo.erase(game.undo.begin());
    }
}

int history_depth(const Game &game)
{
    return static_cast<int>(game.undo.size());
}

void clear_history(Game &game)
{
    game.undo.clear();
}

std::vector<std::string> undo_command(Game &game)
{
    std::vector<std::string> out;
    if (!game.cur.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    if (game.undo.empty()) {
        out.push_back(err_line("NO_UNDO"));
        return out;
    }
    game.cur = game.undo.back();
    game.undo.pop_back();
    out.push_back("OK UNDO " + std::to_string(history_depth(game)));
    return out;
}
