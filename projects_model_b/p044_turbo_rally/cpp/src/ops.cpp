#include "common.hpp"
using namespace std;
using namespace engine;

static void reject_extra(const Params &params, const vector<string> &allowed) {
    for (const auto &entry : params) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw LexError("BAD_KEY");
        }
    }
}

static const vector<string> REG_KEYS = {"id", "name", "class", "grip", "power", "mass", "durability"};
static const vector<string> TUNE_KEYS = {"id", "grip", "power", "mass", "durability"};
static const vector<string> RUN_KEYS = {"id", "stage", "weather", "surface"};

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_vehicle(const Params &params) {
    reject_extra(params, REG_KEYS);
    string id = decode_id(require_param(params, "id"));
    if (registry_.get(id) != nullptr) {
        throw LexError("DUP_ID");
    }
    auto name_it = params.find("name");
    string name = decode_name(name_it == params.end() ? id : name_it->second);
    auto class_it = params.find("class");
    string klass = normalize_class(class_it == params.end() ? "rally" : class_it->second);
    auto grip_it = params.find("grip");
    auto power_it = params.find("power");
    auto mass_it = params.find("mass");
    auto durability_it = params.find("durability");
    i64 grip = decode_int(grip_it == params.end() ? "60" : grip_it->second, 0, 100);
    i64 power = decode_int(power_it == params.end() ? "65" : power_it->second, 0, 100);
    i64 mass = decode_int(mass_it == params.end() ? "45" : mass_it->second, 10, 100);
    i64 durability = decode_int(durability_it == params.end() ? "70" : durability_it->second, 1, 100);
    Vehicle car;
    car.id = id;
    car.name = name;
    car.klass = klass;
    car.grip = grip;
    car.power = power;
    car.mass = mass;
    car.durability = durability;
    journal_.capture("REGISTER");
    registry_.add(car);
    return {"OK REGISTER id=" + id + " class=" + klass};
}

vector<string> OperationEngine::tune(const Params &params) {
    reject_extra(params, TUNE_KEYS);
    string id = decode_id(require_param(params, "id"));
    Vehicle *car = registry_.get(id);
    if (car == nullptr) {
        throw LexError("UNKNOWN_ID");
    }
    static const char *names[] = {"grip", "power", "mass", "durability"};
    i64 deltas[4] = {0, 0, 0, 0};
    bool changed = false;
    for (int index = 0; index < 4; ++index) {
        auto found = params.find(names[index]);
        if (found != params.end()) {
            deltas[index] = decode_int(found->second, -100, 100);
            changed = true;
        }
    }
    if (!changed) {
        throw LexError("SYNTAX");
    }
    i64 proposed[4] = {car->grip + deltas[0], car->power + deltas[1],
                       car->mass + deltas[2], car->durability + deltas[3]};
    static const i64 lows[] = {0, 0, 10, 1};
    static const i64 highs[] = {100, 100, 100, 100};
    for (int index = 0; index < 4; ++index) {
        if (proposed[index] < lows[index] || proposed[index] > highs[index]) {
            throw LexError("BAD_VALUE");
        }
    }
    journal_.capture("TUNE");
    car->grip = proposed[0];
    car->power = proposed[1];
    car->mass = proposed[2];
    car->durability = proposed[3];
    car->tunes += 1;
    ostringstream out;
    out << "OK TUNE id=" << car->id << " grip=" << car->grip
        << " power=" << car->power << " mass=" << car->mass
        << " durability=" << car->durability << " tunes=" << car->tunes;
    return {out.str()};
}

vector<string> OperationEngine::run(const Params &params) {
    reject_extra(params, RUN_KEYS);
    string id = decode_id(require_param(params, "id"));
    Vehicle *car = registry_.get(id);
    if (car == nullptr) {
        throw LexError("UNKNOWN_ID");
    }
    auto stage_it = params.find("stage");
    auto weather_it = params.find("weather");
    auto surface_it = params.find("surface");
    if (stage_it == params.end() || weather_it == params.end() || surface_it == params.end()) {
        throw LexError("SYNTAX");
    }
    i64 stage_value = decode_int(stage_it->second, 1, 12);
    i64 surface = decode_int(surface_it->second, 1, 5);
    string weather = normalize_weather(weather_it->second);
    Attempt attempt = simulate(*car, static_cast<int>(stage_value), weather, surface);
    journal_.capture("RUN");
    registry_.append_result(attempt);
    ostringstream out;
    out << "OK RUN id=" << attempt.id << " stage=" << attempt.stage
        << " weather=" << attempt.weather << " status=" << attempt.status
        << " time_ms=" << attempt.time_ms << " wear=" << attempt.wear;
    return {out.str()};
}

vector<string> OperationEngine::rollback(const Params &params) {
    if (params.size() != 1 || params.count("n") == 0) {
        throw LexError("BAD_KEY");
    }
    i64 steps = decode_int(params.at("n"), 1, 256);
    size_t remaining = 0;
    if (!journal_.rollback(static_cast<size_t>(steps), remaining)) {
        throw LexError("EMPTY");
    }
    return {"OK ROLLBACK depth=" + to_string(remaining)};
}
