#include "app.hpp"

#include <cctype>

namespace {

std::string toUpper(const std::string &text) {
    std::string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        out.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(text[i]))));
    }
    return out;
}

}  // namespace

int accuracyBp(int matches, int moves) {
    if (moves <= 0) {
        return 0;
    }
    return (matches * 10000) / moves;
}

int pairsLeft(const Game &game) {
    return game.count / 2 - game.matches;
}

std::string statsLine(const Game &game) {
    return "STATS " + game.id + " " + game.status + " " + std::to_string(game.moves) + " " +
           std::to_string(game.matches) + " " + std::to_string(pairsLeft(game)) + " " +
           std::to_string(game.score) + " " + std::to_string(accuracyBp(game.matches, game.moves)) +
           " " + std::to_string(game.streak) + " " + std::to_string(game.best);
}

int medianScore(const std::vector<const Game *> &games) {
    if (games.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (size_t i = 0; i < games.size(); i += 1) {
        values.push_back(static_cast<int>(games[i]->score));
    }
    std::sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string totalLine(const GameStore &store) {
    int playing = 0;
    int won = 0;
    int best = 0;
    long long total = 0;
    std::vector<const Game *> all;
    for (GameStore::const_iterator it = store.begin(); it != store.end(); ++it) {
        const Game &game = it->second;
        if (game.status == "won") {
            won += 1;
        } else {
            playing += 1;
        }
        total += game.score;
        if (game.best > best) {
            best = game.best;
        }
        all.push_back(&game);
    }
    return "STATS ALL " + std::to_string(all.size()) + " " + std::to_string(playing) + " " +
           std::to_string(won) + " " + std::to_string(total) + " " + std::to_string(medianScore(all)) +
           " " + std::to_string(best);
}

std::vector<std::string> handleStats(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 1, 1)) {
        return {"ERR ARG_COUNT"};
    }
    if (toUpper(args[0]) == "ALL") {
        return {totalLine(store)};
    }
    Game *game = findGame(store, args[0]);
    if (game == nullptr) {
        return {"ERR NO_GAME"};
    }
    return {statsLine(*game)};
}
