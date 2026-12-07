#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Engine::sign(const vector<string> &args, string &out, string &error) {
    Athlete athlete;
    if (!build_athlete(args, athlete, error)) return false;
    if (registry.has(athlete.ident)) { error = "DUPLICATE"; return false; }
    if (athlete.salary > registry.budget) { error = "FUNDS"; return false; }
    journal.record(registry);
    registry.budget -= athlete.salary;
    registry.add(athlete);
    out = "OK SIGN id=" + athlete.ident + " sport=" + athlete.sport +
          " rating=" + to_string(athlete.rating) + " budget=" + to_string(registry.budget);
    return true;
}

bool Engine::train(const vector<string> &args, string &out, string &error) {
    if (args.size() != 2) { error = "BAD_SYNTAX"; return false; }
    string ident;
    i64 delta = 0;
    if (!parse_word(args[0], 1, 12, ident, error)) return false;
    if (!parse_int(args[1], 1, 10, delta, error)) return false;
    Athlete *athlete = registry.get(ident);
    if (athlete == nullptr) { error = "NOT_FOUND"; return false; }
    i64 cost = delta * 500;
    if (cost > registry.budget) { error = "FUNDS"; return false; }
    journal.record(registry);
    registry.budget -= cost;
    i64 rating = athlete->train(delta);
    out = "OK TRAIN id=" + ident + " rating=" + to_string(rating) +
          " sessions=" + to_string(athlete->sessions) + " budget=" + to_string(registry.budget);
    return true;
}

bool Engine::trade(const vector<string> &args, string &out, string &error) {
    if (args.size() != 2) { error = "BAD_SYNTAX"; return false; }
    string ident;
    i64 price = 0;
    if (!parse_word(args[0], 1, 12, ident, error)) return false;
    if (!parse_int(args[1], 0, 100000, price, error)) return false;
    if (!registry.has(ident)) { error = "NOT_FOUND"; return false; }
    journal.record(registry);
    registry.remove(ident);
    registry.budget += price;
    out = "OK TRADE id=" + ident + " price=" + to_string(price) +
          " roster=" + to_string(registry.size()) + " budget=" + to_string(registry.budget);
    return true;
}

bool Engine::match(const vector<string> &args, string &out, string &error) {
    if (args.size() != 2) { error = "BAD_SYNTAX"; return false; }
    string sport = args[0];
    if (!require_sport(sport, error)) return false;
    i64 opponent = 0;
    if (!parse_int(args[1], 0, 150, opponent, error)) return false;
    vector<Athlete> roster = filter_sport(registry.all(), sport);
    if (roster.empty()) { error = "NO_ROSTER"; return false; }
    i64 rating_total = 0;
    i64 sessions = 0;
    for (const Athlete &athlete : roster) {
        rating_total += athlete.rating;
        sessions += athlete.sessions;
    }
    i64 power = rating_total / static_cast<i64>(roster.size()) +
               min<i64>(12, sessions) + min<i64>(8, static_cast<i64>(roster.size()) * 2);
    string outcome = "LOSS";
    i64 change = -2000;
    if (power > opponent) {
        outcome = "WIN";
        change = 5000;
    } else if (power == opponent) {
        outcome = "DRAW";
        change = 1000;
    }
    journal.record(registry);
    registry.budget = max<i64>(0, registry.budget + change);
    out = "MATCH " + outcome + " power=" + to_string(power) + " opp=" +
          to_string(opponent) + " budget=" + to_string(registry.budget);
    return true;
}

bool Engine::rollback(const vector<string> &args, string &out, string &error) {
    if (args.size() != 1) { error = "BAD_SYNTAX"; return false; }
    i64 count = 0;
    if (!parse_int(args[0], 1, 99, count, error)) return false;
    if (!journal.rollback(registry, count, error)) return false;
    out = "OK ROLLBACK n=" + to_string(count) + " roster=" +
          to_string(registry.size()) + " budget=" + to_string(registry.budget);
    return true;
}

bool Engine::report(const vector<string> &args, string &out, string &error) {
    if (args.size() > 2) { error = "BAD_SYNTAX"; return false; }
    string sport;
    bool filtered = false;
    i64 top = 3;
    if (!args.empty()) {
        sport = args[0];
        if (!require_sport(sport, error)) return false;
        filtered = true;
    }
    if (args.size() == 2 && !parse_int(args[1], 1, 10, top, error)) return false;
    vector<Athlete> players = registry.all();
    if (filtered) players = filter_sport(players, sport);
    vector<string> ranked = top_ids(players, static_cast<size_t>(top));
    out = render_report(players, ranked, registry.budget, filtered ? sport : "all");
    return true;
}

bool Engine::dispatch(const string &command, const vector<string> &args,
                      string &out, string &error) {
    if (command == "SIGN") return sign(args, out, error);
    if (command == "TRAIN") return train(args, out, error);
    if (command == "TRADE") return trade(args, out, error);
    if (command == "MATCH") return match(args, out, error);
    if (command == "ROLLBACK") return rollback(args, out, error);
    if (command == "REPORT") return report(args, out, error);
    error = "UNKNOWN";
    return false;
}

}  // namespace engine
