#include "app.hpp"

Store::Store() {
    team_count = 0;
    game_count = 0;
}

Team *Store::find_team(const std::string &tid) {
    for (std::size_t i = 0; i < teams.size(); i += 1) {
        if (teams[i].active && teams[i].tid == tid) {
            return &teams[i];
        }
    }
    return nullptr;
}

Game *Store::find_game(const std::string &gid) {
    for (std::size_t i = 0; i < games.size(); i += 1) {
        if (games[i].active && games[i].gid == gid) {
            return &games[i];
        }
    }
    return nullptr;
}

bool Store::add_team(const std::string &tid, const std::string &name) {
    if (find_team(tid) != nullptr) {
        return false;
    }
    if (static_cast<int>(teams.size()) >= MAX_TEAMS) {
        return false;
    }
    Team team;
    team.tid = tid;
    team.name = name;
    team.active = true;
    teams.push_back(team);
    team_count += 1;
    return true;
}

bool Store::add_game(const std::string &gid, const std::string &tid, int goals, int assists, int shots, int poss) {
    if (find_game(gid) != nullptr) {
        return false;
    }
    if (static_cast<int>(games.size()) >= MAX_GAMES) {
        return false;
    }
    Game game;
    game.gid = gid;
    game.tid = tid;
    game.goals = goals;
    game.assists = assists;
    game.shots = shots;
    game.poss = poss;
    game.active = true;
    games.push_back(game);
    game_count += 1;
    return true;
}

bool Store::remove_game(const std::string &gid) {
    Game *game = find_game(gid);
    if (game == nullptr) {
        return false;
    }
    game->active = false;
    game_count -= 1;
    return true;
}

bool Store::remove_team(const std::string &tid) {
    Team *team = find_team(tid);
    if (team == nullptr) {
        return false;
    }
    for (std::size_t i = 0; i < games.size(); i += 1) {
        if (games[i].active && games[i].tid == tid) {
            games[i].active = false;
            game_count -= 1;
        }
    }
    team->active = false;
    team_count -= 1;
    return true;
}

std::vector<Game *> Store::games_of(const std::string &tid) {
    std::vector<Game *> result;
    for (std::size_t i = 0; i < games.size(); i += 1) {
        if (games[i].active && games[i].tid == tid) {
            result.push_back(&games[i]);
        }
    }
    return result;
}
