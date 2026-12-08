#include "common.hpp"
#include <iostream>

namespace engine {
using namespace std;

static string status_text(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Dup: return "DUP";
        case Status::State: return "STATE";
        case Status::Cap: return "CAP";
        default: return "OK";
    }
}

static bool handle_report(const LexCommand &cmd, Registry &registry) {
    if (!lex_require(cmd.fields, {"athlete"})) {
        cout << "ERR ARG\n";
        return true;
    }
    const string *athleteId = lex_get(cmd.fields, "athlete");
    Athlete *athlete = reg_find_athlete(registry, *athleteId);
    if (athlete == nullptr) {
        cout << "ERR NOT_FOUND\n";
        return true;
    }
    vector<Plan> plans = reg_completed_plans(registry, athlete->id);
    cout << met_report(*athlete, plans) << "\n";
    return true;
}

static bool handle_leaderboard(const LexCommand &cmd, Registry &registry) {
    if (!lex_require(cmd.fields, {}, {"sport", "top"})) {
        cout << "ERR ARG\n";
        return true;
    }
    string sport;
    if (cmd.fields.count("sport") != 0) {
        sport = *lex_get(cmd.fields, "sport");
        if (!dom_is_sport(sport)) {
            cout << "ERR ARG\n";
            return true;
        }
    }
    int limit = 5;
    if (cmd.fields.count("top") != 0) {
        i64 decoded = 0;
        if (!lex_decode_int(cmd.fields, "top", 1, 20, decoded)) {
            cout << "ERR ARG\n";
            return true;
        }
        limit = static_cast<int>(decoded);
    }
    vector<Athlete> rows = srch_top_k(reg_all_athletes(registry), limit, sport);
    for (const string &line : met_leaderboard(rows)) {
        cout << line << "\n";
    }
    return true;
}

static bool execute(const LexCommand &cmd, Registry &registry, Journal &journal) {
    if (cmd.command == "EXIT" || cmd.command == "QUIT") {
        if (!cmd.fields.empty()) {
            cout << "ERR ARG\n";
            return true;
        }
        return false;
    }
    string line;
    Status status = Status::Ok;
    if (cmd.command == "INIT") {
        status = ops_init(registry, cmd, line);
    } else if (cmd.command == "PLAN") {
        status = ops_plan(registry, cmd, line);
    } else if (cmd.command == "COMPLETE") {
        status = ops_complete(registry, journal, cmd, line);
    } else if (cmd.command == "ROLLBACK") {
        status = ops_rollback(registry, journal, cmd, line);
    } else if (cmd.command == "INSPECT") {
        status = ops_inspect(registry, cmd, line);
    } else if (cmd.command == "REPORT") {
        return handle_report(cmd, registry);
    } else if (cmd.command == "LEADERBOARD") {
        return handle_leaderboard(cmd, registry);
    } else {
        cout << "ERR CMD\n";
        return true;
    }
    if (status == Status::Ok) {
        cout << line << "\n";
    } else {
        cout << "ERR " << status_text(status) << "\n";
    }
    return true;
}
}

int main() {
    using namespace engine;
    using namespace std;
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        LexCommand cmd;
        LexResult parsed = lex_parse(raw, cmd);
        if (parsed == LexResult::Blank) {
            continue;
        }
        if (parsed == LexResult::Syntax) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (!execute(cmd, registry, journal)) {
            break;
        }
    }
    return 0;
}
