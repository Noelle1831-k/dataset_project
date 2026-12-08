#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::ops_register(Registry &registry,
                                    const map<string, string> &args) {
    if (!lex_require_keys(args, {"id", "vehicle", "speed", "accel", "handling"})) {
        return {"ERR SYNTAX"};
    }
    string id;
    if (!lex_valid_id(args.at("id"), id)) return {"ERR ARG"};
    string vehicle = lex_choice(args.at("vehicle"), unordered_set<string>{
        "BOLT", "COMET", "TITAN"});
    i64 speed = 0, accel = 0, handling = 0;
    if (vehicle.empty() || !lex_parse_int(args.at("speed"), 1, 100, speed) ||
        !lex_parse_int(args.at("accel"), 1, 100, accel) ||
        !lex_parse_int(args.at("handling"), 1, 100, handling)) {
        return {"ERR ARG"};
    }
    Racer racer;
    if (!dom_build_racer(id, vehicle, static_cast<int>(speed),
                         static_cast<int>(accel), static_cast<int>(handling), racer)) {
        return {"ERR ARG"};
    }
    if (!registry.add(racer)) return {"ERR EXISTS"};
    return {"OK REGISTERED " + id + " " + vehicle};
}

vector<string> engine::ops_tune(Registry &registry,
                                const map<string, string> &args) {
    if (!lex_require_keys(args, {"id", "setup"})) return {"ERR SYNTAX"};
    string id;
    if (!lex_valid_id(args.at("id"), id)) return {"ERR ARG"};
    string setup = lex_choice(args.at("setup"), unordered_set<string>{
        "BALANCED", "SLICK", "GRIP"});
    if (setup.empty()) return {"ERR ARG"};
    Racer *racer = registry.get(id);
    if (racer == nullptr) return {"ERR NOT_FOUND"};
    racer->setup = setup;
    return {"OK TUNED " + id + " " + setup};
}

vector<string> engine::ops_race(Registry &registry,
                                const map<string, string> &args) {
    if (!lex_require_keys(args, {"track", "weather"})) return {"ERR SYNTAX"};
    string track = lex_choice(args.at("track"), unordered_set<string>{
        "STREET", "RING", "ALPINE"});
    string weather = lex_choice(args.at("weather"), WEATHERS);
    if (track.empty() || weather.empty()) return {"ERR ARG"};
    vector<Racer> entrants = registry.all();
    if (entrants.empty()) return {"ERR EMPTY"};
    struct Result { i64 elapsed; string id; };
    vector<Result> results;
    for (const Racer &racer : entrants) {
        results.push_back({met_simulate(racer, track, weather), racer.id});
    }
    sort(results.begin(), results.end(), [](const Result &left, const Result &right) {
        if (left.elapsed != right.elapsed) return left.elapsed < right.elapsed;
        return left.id < right.id;
    });
    vector<string> lines = {"RACE " + track + " " + weather};
    i64 n = static_cast<i64>(results.size());
    for (i64 index = 0; index < n; ++index) {
        i64 place = index + 1;
        Racer *racer = registry.get(results[static_cast<size_t>(index)].id);
        i64 gain = (n - place) * 10 + (place == 1 ? 20 : 0);
        racer->points += gain;
        racer->races += 1;
        i64 elapsed = results[static_cast<size_t>(index)].elapsed;
        if (racer->best_ms == 0 || elapsed < racer->best_ms) racer->best_ms = elapsed;
        lines.push_back("RANK " + to_string(place) + " " + racer->id + " " +
                        to_string(elapsed) + " " + to_string(gain));
    }
    lines.push_back("SUMMARY racers=" + to_string(n) + " winner=" + results[0].id +
                    " best_ms=" + to_string(results[0].elapsed));
    return lines;
}
