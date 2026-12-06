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

bool listKeyLess(const Game *left, const Game *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->matches != right->matches) {
        return left->matches > right->matches;
    }
    return left->id < right->id;
}

bool keepsGame(const Game &game, const std::string &theme, const std::string &status) {
    if (theme != "all" && game.theme != theme) {
        return false;
    }
    if (status == "all") {
        return true;
    }
    return game.status == status;
}

}  // namespace

std::vector<std::string> handleList(GameStore &store, const std::vector<std::string> &args) {
    if (!expectArity(args, 0, 2)) {
        return {"ERR ARG_COUNT"};
    }
    std::string theme = "all";
    std::string status = "all";
    if (args.size() >= 1) {
        theme = toLower(args[0]);
        if (theme != "all" && !themeExists(theme)) {
            return {"ERR THEME"};
        }
    }
    if (args.size() == 2) {
        status = toLower(args[1]);
        if (status != "playing" && status != "won" && status != "all") {
            return {"ERR STATUS"};
        }
    }
    std::vector<const Game *> selected;
    for (GameStore::const_iterator it = store.begin(); it != store.end(); ++it) {
        if (keepsGame(it->second, theme, status)) {
            selected.push_back(&it->second);
        }
    }
    std::sort(selected.begin(), selected.end(), listKeyLess);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(selected.size()));
    for (size_t i = 0; i < selected.size(); i += 1) {
        const Game *game = selected[i];
        lines.push_back("G " + game->id + " " + game->theme + " " + std::to_string(game->score) + " " +
                        std::to_string(game->matches) + " " + game->status);
    }
    return lines;
}
