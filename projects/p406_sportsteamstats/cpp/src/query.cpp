#include "app.hpp"

Game* byId(App& app, int gid) {
    return app.store.find(gid);
}

std::vector<Game> listAll(App& app) {
    return app.store.all();
}

std::vector<Game> filterTeam(App& app, const std::string& team) {
    return app.store.byTeam(team);
}

std::vector<Game> filterMinGoals(App& app, long long floor) {
    std::vector<Game> rows = app.store.all();
    std::vector<Game> picked;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].goals >= floor) {
            picked.push_back(rows[i]);
        }
    }
    return picked;
}

std::vector<Game> filterRange(App& app, int low, int high) {
    std::vector<Game> rows = app.store.all();
    std::vector<Game> picked;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].gid < low || rows[i].gid > high) {
            continue;
        }
        picked.push_back(rows[i]);
    }
    return picked;
}

long long totalGoals(App& app, const std::string& team) {
    std::vector<Game> rows = app.store.all();
    long long total = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (!team.empty() && rows[i].team != team) {
            continue;
        }
        total += rows[i].goals;
    }
    return total;
}
