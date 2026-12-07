#include "app.hpp"

History::History() : entries() {}

void History::clear() {
    entries.clear();
}

void History::record(const Game &game, int cr, int cc, int ct) {
    if (static_cast<int>(entries.size()) >= MAX_HISTORY) {
        entries.erase(entries.begin());
    }
    Entry entry;
    entry.pr = game.pr;
    entry.pc = game.pc;
    entry.score = game.score;
    entry.ticks = game.ticks;
    entry.moves = game.moves;
    entry.blocked = game.blocked;
    entry.completed = game.completed;
    entry.stars = game.stars;
    entry.totTicks = game.totTicks;
    entry.totMoves = game.totMoves;
    entry.totBlocked = game.totBlocked;
    entry.totStars = game.totStars;
    entry.cr = cr;
    entry.cc = cc;
    entry.ct = ct;
    entries.push_back(entry);
}

bool History::undo(Game &game, std::string &out) {
    if (entries.empty()) {
        return false;
    }
    Entry entry = entries.back();
    entries.pop_back();
    game.pr = entry.pr;
    game.pc = entry.pc;
    game.score = entry.score;
    game.ticks = entry.ticks;
    game.moves = entry.moves;
    game.blocked = entry.blocked;
    game.completed = entry.completed;
    game.stars = entry.stars;
    game.totTicks = entry.totTicks;
    game.totMoves = entry.totMoves;
    game.totBlocked = entry.totBlocked;
    game.totStars = entry.totStars;
    if (entry.ct >= 0) {
        game.put(entry.cr, entry.cc, entry.ct);
    }
    out = "UNDO " + std::to_string(game.pr) + " " + std::to_string(game.pc) + " " +
          std::to_string(game.score) + " " + std::to_string(game.ticks);
    return true;
}
