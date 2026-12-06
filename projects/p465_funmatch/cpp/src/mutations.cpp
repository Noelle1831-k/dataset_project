#include "app.hpp"

#include <cctype>

namespace {

std::string toLower(const std::string &text) {
    std::string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(text[i]))));
    }
    return out;
}

}  // namespace

std::string errLine(const std::string &code) {
    return "ERR " + code;
}

std::vector<std::string> handleCreate(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 4, 4)) {
        return {errLine("ARG_COUNT")};
    }
    std::string gid = args[0];
    std::string theme = toLower(args[1]);
    int rows = 0;
    int cols = 0;
    bool rowsOk = toInt(args[2], rows);
    bool colsOk = toInt(args[3], cols);
    if (!isId(gid)) {
        return {errLine("SYNTAX")};
    }
    if (!themeExists(theme)) {
        return {errLine("THEME")};
    }
    if (!rowsOk || !colsOk || !validateDims(rows, cols)) {
        return {errLine("DIM")};
    }
    if (findGame(store, gid) != nullptr) {
        return {errLine("EXISTS")};
    }
    if (store.size() >= static_cast<size_t>(MAX_GAMES)) {
        return {errLine("LIMIT")};
    }
    Game game = createGame(gid, theme, rows, cols);
    store[gid] = game;
    return {"OK CREATED " + gid + " " + std::to_string(game.count)};
}

std::vector<std::string> handleFlip(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 2, 2)) {
        return {errLine("ARG_COUNT")};
    }
    Game *game = findGame(store, args[0]);
    if (game == nullptr) {
        return {errLine("NO_GAME")};
    }
    if (game->status == "won") {
        return {errLine("STATUS")};
    }
    int card = parseIndex(args[1], game->count);
    if (card < 0) {
        return {errLine("INDEX")};
    }
    if (game->state[card] != 0) {
        return {errLine("CARD_STATE")};
    }
    pushHistory(*game);
    game->state[card] = 1;
    std::string symbol = game->cards[card];
    if (game->pending < 0) {
        game->pending = card;
        return {"OK REVEAL " + game->id + " " + std::to_string(card) + " " + symbol};
    }
    int first = game->pending;
    game->pending = -1;
    game->moves += 1;
    if (game->cards[first] == symbol) {
        game->state[first] = 2;
        game->state[card] = 2;
        game->matches += 1;
        game->streak += 1;
        if (game->streak > game->best) {
            game->best = game->streak;
        }
        game->score += 100 + 25 * game->streak;
        std::vector<std::string> lines;
        lines.push_back("OK MATCH " + game->id + " " + std::to_string(card) + " " + symbol + " " +
                        std::to_string(game->score));
        if (game->matches == game->count / 2) {
            game->status = "won";
            lines.push_back("OK WIN " + game->id + " " + std::to_string(game->score) + " " +
                            std::to_string(game->moves));
        }
        return lines;
    }
    game->state[first] = 0;
    game->state[card] = 0;
    game->streak = 0;
    game->score = game->score - 10;
    if (game->score < 0) {
        game->score = 0;
    }
    return {"OK MISS " + game->id + " " + std::to_string(card) + " " + symbol + " " +
            std::to_string(game->score)};
}

std::vector<std::string> handleUndo(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 1, 1)) {
        return {errLine("ARG_COUNT")};
    }
    Game *game = findGame(store, args[0]);
    if (game == nullptr) {
        return {errLine("NO_GAME")};
    }
    if (!restoreHistory(*game)) {
        return {errLine("NO_HISTORY")};
    }
    return {"OK UNDO " + game->id + " " + std::to_string(game->score)};
}

std::vector<std::string> handleRemove(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 1, 1)) {
        return {errLine("ARG_COUNT")};
    }
    std::string gid = args[0];
    GameStore::iterator it = store.find(gid);
    if (it == store.end()) {
        return {errLine("NO_GAME")};
    }
    store.erase(it);
    return {"OK REMOVED " + gid};
}
