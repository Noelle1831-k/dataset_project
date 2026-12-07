#include "app.hpp"

std::vector<Game *> sort_by_gid(std::vector<Game *> games) {
    std::size_t index = 1;
    while (index < games.size()) {
        Game *current = games[index];
        std::size_t cursor = index;
        while (cursor > 0 && games[cursor - 1]->gid > current->gid) {
            games[cursor] = games[cursor - 1];
            cursor -= 1;
        }
        games[cursor] = current;
        index += 1;
    }
    return games;
}

std::vector<std::string> list_games(Store &st, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR USAGE");
        return lines;
    }
    const std::string &tid = args[0];
    if (!valid_id(tid)) {
        lines.push_back("ERR BAD_ID");
        return lines;
    }
    if (st.find_team(tid) == nullptr) {
        lines.push_back("ERR NO_TEAM");
        return lines;
    }
    std::vector<Game *> games = sort_by_gid(st.games_of(tid));
    if (games.empty()) {
        lines.push_back("OK LIST EMPTY");
        return lines;
    }
    for (std::size_t i = 0; i < games.size(); i += 1) {
        Game *game = games[i];
        std::string line = "GAME " + game->gid + " " + game->tid;
        line += " " + std::to_string(game->goals) + " " + std::to_string(game->assists);
        line += " " + std::to_string(game->shots) + " " + std::to_string(game->poss);
        lines.push_back(line);
    }
    return lines;
}
