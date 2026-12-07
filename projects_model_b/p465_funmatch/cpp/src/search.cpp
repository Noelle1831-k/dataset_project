#include "common.hpp"

namespace engine {

using namespace std;

namespace {
bool nameLess(const Player &left, const Player &right) {
    return left.name < right.name;
}
}

bool matchesFilters(const Player &player, const string &theme,
                    const string &difficulty, i64 minScore) {
    if (!theme.empty() && player.theme != theme) {
        return false;
    }
    if (!difficulty.empty() && player.difficulty != difficulty) {
        return false;
    }
    return player.bestScore >= minScore;
}

vector<Player> sortForFilter(vector<Player> players) {
    sort(players.begin(), players.end(), [](const Player &left, const Player &right) {
        if (left.bestScore != right.bestScore) {
            return left.bestScore > right.bestScore;
        }
        return nameLess(left, right);
    });
    return players;
}

vector<Player> rankForBoard(vector<Player> players, i64 minGames) {
    vector<Player> eligible;
    for (const Player &player : players) {
        if (player.games >= minGames) {
            eligible.push_back(player);
        }
    }
    sort(eligible.begin(), eligible.end(), [](const Player &left, const Player &right) {
        if (left.bestScore != right.bestScore) {
            return left.bestScore > right.bestScore;
        }
        if (left.games != right.games) {
            return left.games > right.games;
        }
        return nameLess(left, right);
    });
    return eligible;
}

SearchService::SearchService(Registry &registry) : repository(&registry) {}

string SearchService::handleFilter(const map<string, string> &fields) {
    allowOnly(fields, {"theme", "difficulty", "min_score"});
    const string theme = fields.count("theme") > 0
        ? validateTheme(fields.at("theme")) : "";
    const string difficulty = fields.count("difficulty") > 0
        ? validateDifficulty(fields.at("difficulty")) : "";
    const i64 minScore = fields.count("min_score") > 0
        ? parseUint(fields.at("min_score")) : 0;
    vector<Player> selected;
    for (const Player &player : repository->all()) {
        if (matchesFilters(player, theme, difficulty, minScore)) {
            selected.push_back(player);
        }
    }
    return renderFilter(sortForFilter(selected));
}

string SearchService::handleLeaderboard(const map<string, string> &fields) {
    allowOnly(fields, {"top", "theme", "difficulty", "min_games"});
    if (fields.count("top") == 0) {
        throw ProtocolError("ARG");
    }
    const i64 top = parseUint(fields.at("top"));
    if (top < 1 || top > 10) {
        throw ProtocolError("TOP");
    }
    const string theme = fields.count("theme") > 0
        ? validateTheme(fields.at("theme")) : "";
    const string difficulty = fields.count("difficulty") > 0
        ? validateDifficulty(fields.at("difficulty")) : "";
    const i64 minGames = fields.count("min_games") > 0
        ? parseUint(fields.at("min_games")) : 0;
    vector<Player> eligible;
    for (const Player &player : repository->all()) {
        const bool themeOk = theme.empty() || player.theme == theme;
        const bool difficultyOk =
            difficulty.empty() || player.difficulty == difficulty;
        if (themeOk && difficultyOk) {
            eligible.push_back(player);
        }
    }
    vector<Player> ranked = rankForBoard(eligible, minGames);
    if (ranked.size() > static_cast<size_t>(top)) {
        ranked.resize(static_cast<size_t>(top));
    }
    return renderLeaderboard(ranked);
}

} // namespace engine
