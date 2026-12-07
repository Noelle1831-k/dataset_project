#include "common.hpp"

using namespace engine;
using namespace std;

namespace {

using Handler = Status (*)(OperationEngine &, const Args &, vector<string> &);

Status route_register(OperationEngine &engine, const Args &args, vector<string> &out) {
    RegisterResult payload;
    Status status = engine.register_athlete(args, payload);
    if (status != Status::Ok) {
        return status;
    }
    out.push_back("OK REGISTER id=" + payload.id + " name=" + payload.name + " sport=" + payload.sport);
    return Status::Ok;
}

Status route_log(OperationEngine &engine, const Args &args, vector<string> &out) {
    LogResult payload;
    Status status = engine.log_shot(args, payload);
    if (status != Status::Ok) {
        return status;
    }
    out.push_back("OK LOG shot=" + to_string(payload.shot) + " athlete=" + payload.athlete +
                  " dist=" + to_string(payload.dist) + " outcome=" + payload.outcome);
    return Status::Ok;
}

Status route_update(OperationEngine &engine, const Args &args, vector<string> &out) {
    UpdateResult payload;
    Status status = engine.update_shot(args, payload);
    if (status != Status::Ok) {
        return status;
    }
    out.push_back(format_update(payload));
    return Status::Ok;
}

Status route_remove(OperationEngine &engine, const Args &args, vector<string> &out) {
    RemoveResult payload;
    Status status = engine.remove_shot(args, payload);
    if (status != Status::Ok) {
        return status;
    }
    out.push_back("OK REMOVE shot=" + to_string(payload.shot) + " athlete=" + payload.athlete);
    return Status::Ok;
}

Status route_rollback(OperationEngine &engine, const Args &args, vector<string> &out) {
    RollbackResult payload;
    Status status = engine.rollback(args, payload);
    if (status != Status::Ok) {
        return status;
    }
    out.push_back("OK ROLLBACK steps=" + to_string(payload.steps) + " shots=" + to_string(payload.shots) +
                  " athletes=" + to_string(payload.athletes));
    return Status::Ok;
}

Status route_report(OperationEngine &engine, const Args &args, vector<string> &out) {
    Status status = check_keys(args, {"athlete", "type", "outcome", "min_dist", "max_dist"});
    if (status != Status::Ok) {
        return status;
    }
    string raw;
    status = fetch(args, "athlete", raw);
    if (status != Status::Ok) {
        return status;
    }
    string athlete_id;
    status = decode_id(raw, athlete_id);
    if (status != Status::Ok) {
        return status;
    }
    const Athlete *athlete = engine.store().get_athlete(athlete_id);
    if (athlete == nullptr) {
        return Status::NoAthlete;
    }
    Args filter_args;
    for (Args::const_iterator it = args.begin(); it != args.end(); ++it) {
        if (it->first != "athlete") {
            filter_args.insert(*it);
        }
    }
    Filters filters;
    status = parse_filters(filter_args, filters);
    if (status != Status::Ok) {
        return status;
    }
    const vector<Shot> shots = engine.store().shots_for(athlete_id);
    const Summary stats = summarize(select(shots, filters));
    out.push_back(format_report(*athlete, stats, engine.alert_for(athlete_id)));
    return Status::Ok;
}

Status route_leaderboard(OperationEngine &engine, const Args &args, vector<string> &out) {
    Status status = check_keys(args, {"metric", "top", "sport"});
    if (status != Status::Ok) {
        return status;
    }
    string raw_metric;
    status = fetch(args, "metric", raw_metric);
    if (status != Status::Ok) {
        return status;
    }
    string metric;
    status = decode_choice(raw_metric, metric_values(), metric);
    if (status != Status::Ok) {
        return status;
    }
    string raw_top = "3";
    Args::const_iterator it = args.find("top");
    if (it != args.end()) {
        raw_top = it->second;
    }
    i64 top = 0;
    status = decode_int(raw_top, 1, 50, top);
    if (status != Status::Ok) {
        return status;
    }
    string sport;
    bool has_sport = false;
    it = args.find("sport");
    if (it != args.end()) {
        status = decode_choice(it->second, sport_values(), sport);
        if (status != Status::Ok) {
            return status;
        }
        has_sport = true;
    }
    vector<Entry> entries;
    const vector<Athlete> athletes = engine.store().all_athletes();
    for (size_t idx = 0; idx < athletes.size(); ++idx) {
        if (has_sport && athletes[idx].sport != sport) {
            continue;
        }
        const vector<Shot> shots = engine.store().shots_for(athletes[idx].id);
        if (shots.empty()) {
            continue;
        }
        Entry entry;
        entry.athlete_id = athletes[idx].id;
        entry.name = athletes[idx].name;
        entry.sport = athletes[idx].sport;
        entry.attempts = static_cast<i64>(shots.size());
        for (size_t pos = 0; pos < shots.size(); ++pos) {
            if (is_made(shots[pos])) {
                entry.made += 1;
            }
        }
        entry.acc_bps = entry.made * 10000 / entry.attempts;
        entries.push_back(entry);
    }
    vector<Entry> ranked = rank_athletes(entries, metric);
    if (ranked.size() > static_cast<size_t>(top)) {
        ranked.resize(static_cast<size_t>(top));
    }
    out = format_leaderboard(metric, ranked);
    return Status::Ok;
}

struct Route {
    const char *name;
    Handler handler;
};

const Route ROUTES[] = {
    {"REGISTER", route_register},
    {"LOG", route_log},
    {"UPDATE", route_update},
    {"REMOVE", route_remove},
    {"ROLLBACK", route_rollback},
    {"REPORT", route_report},
    {"LEADERBOARD", route_leaderboard},
};

Handler find_route(const string &command) {
    for (size_t idx = 0; idx < sizeof(ROUTES) / sizeof(ROUTES[0]); ++idx) {
        if (command == ROUTES[idx].name) {
            return ROUTES[idx].handler;
        }
    }
    return nullptr;
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n\v\f") == string::npos) {
            continue;
        }
        string command;
        Args args;
        Status status = tokenize(line, command, args);
        if (status != Status::Ok) {
            cout << "ERR " << status_code(status) << "\n";
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        Handler handler = find_route(command);
        if (handler == nullptr) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        vector<string> lines;
        status = handler(engine, args, lines);
        if (status != Status::Ok) {
            cout << "ERR " << status_code(status) << "\n";
            continue;
        }
        for (size_t idx = 0; idx < lines.size(); ++idx) {
            cout << lines[idx] << "\n";
        }
    }
    return 0;
}
