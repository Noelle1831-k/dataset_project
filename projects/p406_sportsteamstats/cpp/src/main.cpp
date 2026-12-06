#include "app.hpp"

#include <cstdlib>
#include <sstream>

namespace {

void handleAdd(App& app, const std::vector<std::string>& argv,
               std::vector<std::string>& out) {
    Entry entry = addGame(app, argv);
    record(app, entry);
    out.push_back("OK ADD");
}

void handleUpdate(App& app, const std::vector<std::string>& argv,
                  std::vector<std::string>& out) {
    Entry entry = updateGame(app, argv);
    record(app, entry);
    out.push_back("OK UPDATE");
}

void handleDelete(App& app, const std::vector<std::string>& argv,
                  std::vector<std::string>& out) {
    Entry entry = deleteGame(app, argv);
    record(app, entry);
    out.push_back("OK DELETE");
}

void handleGoal(App& app, const std::vector<std::string>& argv,
                std::vector<std::string>& out) {
    Entry entry = scoreGoals(app, argv);
    record(app, entry);
    out.push_back("OK GOAL");
}

void handleQuery(App& app, const std::vector<std::string>& argv,
                 std::vector<std::string>& out) {
    if (argv.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int gid = 0;
    if (!parsePositive(argv[1], gid)) {
        out.push_back("ERR ARG");
        return;
    }
    Game* game = byId(app, gid);
    if (game == NULL) {
        out.push_back("ERR NO_ID");
        return;
    }
    out.push_back(formatGame(*game));
}

void handleTop(App& app, const std::vector<std::string>& argv,
               std::vector<std::string>& out) {
    if (argv.size() < 2 || argv.size() > 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long k = 0;
    if (!parseInt(argv[1], k) || k <= 0) {
        out.push_back("ERR ARG");
        return;
    }
    long long floor = 0;
    if (argv.size() == 3) {
        if (!parseNonNegative(argv[2], floor)) {
            out.push_back("ERR ARG");
            return;
        }
    }
    std::vector<Game> rows = filterMinGoals(app, floor);
    if (rows.empty()) {
        out.push_back("TOP empty");
        return;
    }
    std::vector<Game> ranked = sortRows(rows);
    std::size_t limit = static_cast<std::size_t>(k);
    for (std::size_t i = 0; i < ranked.size(); ++i) {
        if (i >= limit) {
            break;
        }
        out.push_back(formatRank(static_cast<int>(i + 1), ranked[i]));
    }
}

void handleStats(App& app, const std::vector<std::string>& argv,
                 std::vector<std::string>& out) {
    if (argv.size() > 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::string team;
    bool scoped = false;
    if (argv.size() == 2) {
        if (!parseTeam(argv[1], team)) {
            out.push_back("ERR ARG");
            return;
        }
        scoped = true;
    }
    std::vector<Game> rows = scoped ? collectTeam(app, team) : collectAll(app);
    out.push_back(formatStats(rows, team, scoped));
}

void handleUndo(App& app, const std::vector<std::string>& argv,
                std::vector<std::string>& out) {
    if (argv.size() != 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int gid = rollback(app);
    std::ostringstream text;
    text << "OK UNDO " << gid;
    out.push_back(text.str());
}

}

bool dispatch(App& app, const std::string& line, std::vector<std::string>& out) {
    std::vector<std::string> argv = tokenize(line);
    if (argv.empty()) {
        return true;
    }
    const std::string& name = argv[0];
    if (name == "QUIT") {
        return false;
    }
    if (!isCommand(name)) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    try {
        if (name == "ADD") {
            handleAdd(app, argv, out);
        } else if (name == "UPDATE") {
            handleUpdate(app, argv, out);
        } else if (name == "DELETE") {
            handleDelete(app, argv, out);
        } else if (name == "GOAL") {
            handleGoal(app, argv, out);
        } else if (name == "QUERY") {
            handleQuery(app, argv, out);
        } else if (name == "TOP") {
            handleTop(app, argv, out);
        } else if (name == "STATS") {
            handleStats(app, argv, out);
        } else if (name == "UNDO") {
            handleUndo(app, argv, out);
        }
    } catch (const MutationError& err) {
        out.push_back(err.what());
    } catch (const std::exception& err) {
        out.push_back("ERR SYNTAX");
    }
    return true;
}

int main(void) {
    App app;
    std::vector<std::string> out;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!dispatch(app, line, out)) {
            break;
        }
    }
    for (std::size_t i = 0; i < out.size(); ++i) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
