#include "common.hpp"

using namespace std;
using namespace engine;

int engine::routeScore(const Racer &racer, const string &route, int traffic, int heat) {
    int base = 0;
    int hazard = 0;
    if (route == "city") {
        base = 2 * racer.speed + 3 * racer.handling + 2 * racer.nitro + 40;
        hazard = 35 * traffic + 25 * heat;
    } else if (route == "highway") {
        base = 4 * racer.speed + racer.handling + 2 * racer.nitro + 40;
        hazard = 30 * traffic + 30 * heat;
    } else {
        base = 2 * racer.speed + 2 * racer.handling + 4 * racer.nitro + 40;
        hazard = 45 * traffic + 20 * heat;
    }
    const int score = base - hazard;
    return score > 0 ? score : 0;
}

int engine::bustedOn(const Racer &racer, const string &route, int traffic, int heat) {
    if (heat >= 8 && racer.handling < 60) {
        return 1;
    }
    if (route == "alley" && traffic >= 7 && racer.speed >= 85) {
        return 1;
    }
    return 0;
}

vector<string> engine::registerRacer(Registry &registry, JournalLog &journal,
                                      const Args &args) {
    const vector<string> required = {"id", "crew", "class", "speed", "handling", "nitro"};
    if (missing(args, required) || rejectExtra(args, required)) {
        return {"ERR ARG"};
    }
    const auto rid = parseName(args.at("id"));
    const auto crew = parseName(args.at("crew"));
    const vector<string> classes = {"stock", "muscle", "tuner"};
    const auto klass = decodeChoice(args.at("class"), classes);
    int speed = 0;
    int handling = 0;
    int nitro = 0;
    const bool speed_ok = parseInteger(args.at("speed"), 0, 100, speed);
    const bool handling_ok = parseInteger(args.at("handling"), 0, 100, handling);
    const bool nitro_ok = parseInteger(args.at("nitro"), 0, 100, nitro);
    if (!rid || !crew || !klass || !speed_ok || !handling_ok || !nitro_ok) {
        return {"ERR ARG"};
    }
    if (registry.find(*rid) != nullptr) {
        return {"ERR EXISTS"};
    }
    if (registry.count() >= registry.limit()) {
        return {"ERR LIMIT"};
    }
    journal.record("REGISTER " + *rid, registry.snapshot());
    const Racer racer = makeRacer(*rid, *crew, *klass, speed, handling, nitro);
    registry.add(racer);
    ostringstream out;
    out << "OK REGISTER id=" << racer.rid << " class=" << racer.klass
        << " speed=" << racer.speed << " handling=" << racer.handling
        << " nitro=" << racer.nitro << " count=" << registry.count();
    return {out.str()};
}

vector<string> engine::tuneRacer(Registry &registry, JournalLog &journal,
                                  const Args &args) {
    const vector<string> required = {"id", "stat", "delta"};
    if (missing(args, required) || rejectExtra(args, required)) {
        return {"ERR ARG"};
    }
    const auto rid = parseName(args.at("id"));
    const vector<string> stats = {"speed", "handling", "nitro"};
    const auto stat = decodeChoice(args.at("stat"), stats);
    int delta = 0;
    const bool delta_ok = parseInteger(args.at("delta"), -20, 20, delta);
    Racer *racer = rid ? registry.find(*rid) : nullptr;
    if (!stat || !delta_ok) {
        return {"ERR ARG"};
    }
    if (racer == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    journal.record("TUNE " + *rid, registry.snapshot());
    const int value = clampStat(getStat(*racer, *stat) + delta);
    setStat(*racer, *stat, value);
    ostringstream out;
    out << "OK TUNE id=" << *rid << " stat=" << *stat << " value=" << value;
    return {out.str()};
}

vector<string> engine::runRace(Registry &registry, JournalLog &journal,
                                const Args &args) {
    const vector<string> required = {"id", "route", "traffic", "heat"};
    if (missing(args, required) || rejectExtra(args, required)) {
        return {"ERR ARG"};
    }
    const auto rid = parseName(args.at("id"));
    const vector<string> routes = {"city", "highway", "alley"};
    const auto route = decodeChoice(args.at("route"), routes);
    int traffic = 0;
    int heat = 0;
    const bool traffic_ok = parseInteger(args.at("traffic"), 0, 10, traffic);
    const bool heat_ok = parseInteger(args.at("heat"), 0, 10, heat);
    Racer *racer = rid ? registry.find(*rid) : nullptr;
    if (!route || !traffic_ok || !heat_ok) {
        return {"ERR ARG"};
    }
    if (racer == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    journal.record("RUN " + *rid, registry.snapshot());
    const int busted = bustedOn(*racer, *route, traffic, heat);
    int score = routeScore(*racer, *route, traffic, heat);
    if (busted != 0) {
        score = 0;
    }
    registry.record(*racer, score, busted);
    racer->runs += 1;
    racer->total += score;
    if (score > racer->best) {
        racer->best = score;
    }
    racer->busts += busted;
    racer->last_score = score;
    ostringstream out;
    out << "OK RUN id=" << *rid << " route=" << *route << " score=" << score
        << " busted=" << busted << " total=" << racer->total;
    return {out.str()};
}

vector<string> engine::undoLast(Registry &registry, JournalLog &journal,
                                 const Args &args) {
    if (!args.empty()) {
        return {"ERR ARG"};
    }
    string label;
    if (!journal.undo(registry, label)) {
        return {"ERR EMPTY"};
    }
    ostringstream out;
    out << "OK UNDO action=" << label << " count=" << registry.count();
    return {out.str()};
}
