#include "common.hpp"

using namespace std;
using namespace engine;

static FilterSpec filter_args(const Pairs &pairs) {
    optional_keys(pairs, {"mode", "origin", "destination", "max_duration", "max_cost"});
    FilterSpec spec;
    auto found = pairs.find("mode");
    if (found != pairs.end()) {
        if (!is_mode(found->second)) {
            fail("ERR BAD_ARG");
        }
        spec.has_mode = true;
        spec.mode = found->second;
    }
    found = pairs.find("origin");
    if (found != pairs.end()) {
        spec.has_origin = true;
        spec.origin = parse_token(found->second);
    }
    found = pairs.find("destination");
    if (found != pairs.end()) {
        spec.has_destination = true;
        spec.destination = parse_token(found->second);
    }
    found = pairs.find("max_duration");
    if (found != pairs.end()) {
        spec.has_max_duration = true;
        spec.max_duration = parse_int(found->second, 1, 10000);
    }
    found = pairs.find("max_cost");
    if (found != pairs.end()) {
        spec.has_max_cost = true;
        spec.max_cost = parse_int(found->second, 0, 10000000);
    }
    return spec;
}

static vector<string> dispatch(Operations &engine, const string &command,
                               const vector<string> &tokens) {
    const Pairs pairs = parse_pairs(tokens);
    if (command == "REGISTER") {
        require_exact(pairs, register_keys());
        return {"OK REGISTER " + engine.register_trip(pairs)};
    }
    if (command == "UPDATE") {
        optional_keys(pairs, {"id", "mode", "duration_min", "cost_cents", "seats"});
        return {"OK UPDATE " + engine.update(pairs)};
    }
    if (command == "REMOVE") {
        require_exact(pairs, {"id"});
        return {"OK REMOVE " + engine.remove(pairs)};
    }
    if (command == "ROLLBACK") {
        require_exact(pairs, {"steps"});
        return {"OK ROLLBACK " + to_string(engine.rollback(pairs))};
    }
    if (command == "FILTER") {
        return format_filter(filter_trips(engine.registry().all_trips(), filter_args(pairs)));
    }
    if (command == "PLAN") {
        require_exact(pairs, {"origin", "destination", "max_duration", "budget_cents"});
        const string origin = parse_token(pairs.at("origin"));
        const string destination = parse_token(pairs.at("destination"));
        const i64 max_duration = parse_int(pairs.at("max_duration"), 1, 10000);
        const i64 budget = parse_int(pairs.at("budget_cents"), 0, 10000000);
        const PlanResult best = plan_best(
            engine.registry().all_trips(), origin, destination, max_duration, budget);
        if (best.status == Status::Empty) {
            fail("ERR NO_PLAN");
        }
        return format_plan(best.trip, best.score);
    }
    if (command == "REPORT") {
        optional_keys(pairs, {"mode"});
        vector<Trip> trips = engine.registry().all_trips();
        auto found = pairs.find("mode");
        if (found != pairs.end()) {
            if (!is_mode(found->second)) {
                fail("ERR BAD_ARG");
            }
            trips.erase(remove_if(trips.begin(), trips.end(), [&](const Trip &trip) {
                return trip.mode != found->second;
            }), trips.end());
        }
        return format_report(trips);
    }
    fail("ERR UNKNOWN_CMD");
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    Operations engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        vector<string> tokens = tokenize_line(line);
        string command = tokens.front();
        transform(command.begin(), command.end(), command.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (command == "EXIT" || command == "QUIT") {
            return 0;
        }
        try {
            const vector<string> output = dispatch(engine, command, {tokens.begin() + 1, tokens.end()});
            for (const string &row : output) {
                cout << row << '\n';
            }
        } catch (const EngineError &error) {
            cout << error.code << '\n';
        } catch (...) {
            cout << "ERR BAD_ARG\n";
        }
    }
    return 0;
}
