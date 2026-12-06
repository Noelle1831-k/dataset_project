#include "app.hpp"

MutationError::MutationError(const std::string& text) : code(text) {
}

const char* MutationError::what() const noexcept {
    return code.c_str();
}

namespace {

Game& findGame(App& app, int gid) {
    Game* game = app.store.find(gid);
    if (game == NULL) {
        throw MutationError("ERR NO_ID");
    }
    return *game;
}

}

Entry addGame(App& app, const std::vector<std::string>& argv) {
    if (!validArity(argv.size(), 7)) {
        throw MutationError("ERR SYNTAX");
    }
    int gid = 0;
    std::string team;
    long long goals = 0;
    long long assists = 0;
    long long shots = 0;
    long long poss = 0;
    if (!parsePositive(argv[1], gid) || !parseTeam(argv[2], team) ||
        !parseNonNegative(argv[3], goals)) {
        throw MutationError("ERR ARG");
    }
    if (!parseNonNegative(argv[4], assists) ||
        !parseNonNegative(argv[5], shots) || !parsePercent(argv[6], poss)) {
        throw MutationError("ERR ARG");
    }
    if (app.store.has(gid)) {
        throw MutationError("ERR DUP_ID");
    }
    if (app.store.size() >= app.store.capacity) {
        throw MutationError("ERR ARG");
    }
    Game game(gid, team, goals, assists, shots, poss);
    app.store.insert(game);
    return Entry("add", game, 0);
}

Entry updateGame(App& app, const std::vector<std::string>& argv) {
    if (!validArity(argv.size(), 4)) {
        throw MutationError("ERR SYNTAX");
    }
    int gid = 0;
    if (!parsePositive(argv[1], gid)) {
        throw MutationError("ERR ARG");
    }
    const std::string& field = argv[2];
    if (!isField(field)) {
        throw MutationError("ERR ARG");
    }
    Game& game = findGame(app, gid);
    Game before = game.clone();
    if (field == "team") {
        std::string value;
        if (!parseTeam(argv[3], value)) {
            throw MutationError("ERR ARG");
        }
        game.team = value;
    } else {
        long long value = 0;
        bool ok = false;
        if (field == "possession") {
            ok = parsePercent(argv[3], value);
        } else {
            ok = parseNonNegative(argv[3], value);
        }
        if (!ok) {
            throw MutationError("ERR ARG");
        }
        if (field == "goals") {
            game.goals = value;
        } else if (field == "assists") {
            game.assists = value;
        } else if (field == "shots") {
            game.shots = value;
        } else {
            game.possession = value;
        }
    }
    return Entry("update", before, 0);
}

Entry deleteGame(App& app, const std::vector<std::string>& argv) {
    if (!validArity(argv.size(), 2)) {
        throw MutationError("ERR SYNTAX");
    }
    int gid = 0;
    if (!parsePositive(argv[1], gid)) {
        throw MutationError("ERR ARG");
    }
    Game removed;
    if (!app.store.remove(gid, removed)) {
        throw MutationError("ERR NO_ID");
    }
    return Entry("delete", removed, 0);
}

Entry scoreGoals(App& app, const std::vector<std::string>& argv) {
    if (!validArity(argv.size(), 3)) {
        throw MutationError("ERR SYNTAX");
    }
    int gid = 0;
    int amount = 0;
    if (!parsePositive(argv[1], gid) || !parsePositive(argv[2], amount)) {
        throw MutationError("ERR ARG");
    }
    Game& game = findGame(app, gid);
    Game before = game.clone();
    if (game.goals + amount > 1000000LL) {
        throw MutationError("ERR ARG");
    }
    game.goals += amount;
    return Entry("goal", before, amount);
}

bool applyAdd(App& app, const Game& game) {
    if (app.store.has(game.gid)) {
        return false;
    }
    return app.store.insert(game);
}

bool applyGoal(App& app, const Game& game, long long amount) {
    Game* target = app.store.find(game.gid);
    if (target == NULL) {
        return false;
    }
    target->goals += amount;
    return true;
}
