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

bool rankKeyLess(const Game *left, const Game *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->matches != right->matches) {
        return left->matches > right->matches;
    }
    if (left->moves != right->moves) {
        return left->moves < right->moves;
    }
    return left->id < right->id;
}

}  // namespace

std::vector<const Game *> collectRanked(const GameStore &store, const std::string &theme) {
    std::vector<const Game *> pool;
    for (GameStore::const_iterator it = store.begin(); it != store.end(); ++it) {
        if (it->second.theme == theme) {
            pool.push_back(&it->second);
        }
    }
    std::sort(pool.begin(), pool.end(), rankKeyLess);
    return pool;
}

std::vector<std::string> handleRank(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 2, 2)) {
        return {"ERR ARG_COUNT"};
    }
    std::string theme = toLower(args[0]);
    if (!themeExists(theme)) {
        return {"ERR THEME"};
    }
    int width = 0;
    if (!toInt(args[1], width) || width < 1 || width > RANK_LIMIT) {
        return {"ERR RANGE"};
    }
    std::vector<const Game *> pool = collectRanked(store, theme);
    int take = width < static_cast<int>(pool.size()) ? width : static_cast<int>(pool.size());
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(take));
    int position = 0;
    while (position < take) {
        const Game *game = pool[position];
        lines.push_back("R " + std::to_string(position + 1) + " " + game->id + " " +
                        std::to_string(game->score) + " " + std::to_string(game->matches));
        position += 1;
    }
    return lines;
}
