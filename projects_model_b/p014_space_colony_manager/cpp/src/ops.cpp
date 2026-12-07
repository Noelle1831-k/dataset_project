#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() = default;

void OperationEngine::require_args(const map<string, string>& args,
                                   initializer_list<string> allowed) const {
    for (const auto& entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw GameError("ARG", "key=" + entry.first);
        }
    }
}

void OperationEngine::ready() const {
    if (!ready_) {
        throw GameError("STATE", "init_required");
    }
}

bool OperationEngine::initialized() const {
    return ready_;
}

const ColonyState& OperationEngine::state() const {
    return state_;
}

const Registry& OperationEngine::registry() const {
    return registry_;
}

const Journal& OperationEngine::journal() const {
    return journal_;
}

Snapshot OperationEngine::save() {
    Snapshot snap;
    snap.state = state_;
    snap.structures = registry_.snapshot();
    journal_.push(snap);
    return snap;
}

void OperationEngine::load(const Snapshot& snap) {
    state_ = snap.state;
    registry_.restore(snap.structures);
}

vector<string> OperationEngine::init_colony(const map<string, string>& args) {
    require_args(args, {"name", "planet"});
    if (args.find("name") == args.end() || args.find("planet") == args.end()) {
        throw GameError("ARG", "missing=name_planet");
    }
    const string name = args.at("name");
    const string planet = lower_copy(args.at("planet"));
    bool name_ok = !name.empty() && name.size() <= 20 &&
                   isalpha(static_cast<unsigned char>(name[0]));
    for (size_t index = 1; name_ok && index < name.size(); ++index) {
        const unsigned char ch = static_cast<unsigned char>(name[index]);
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            name_ok = false;
        }
    }
    if (!name_ok) {
        throw GameError("ARG", "key=name");
    }
    if (PLANETS.find(planet) == PLANETS.end()) {
        throw GameError("ARG", "key=planet");
    }
    state_ = ColonyState(name, planet);
    registry_.reset();
    journal_.reset();
    ready_ = true;
    return {"OK INIT name=" + name + " planet=" + planet + " turn=0"};
}

vector<string> OperationEngine::build(const map<string, string>& args) {
    require_args(args, {"kind"});
    ready();
    if (args.find("kind") == args.end()) {
        throw GameError("ARG", "missing=kind");
    }
    const string kind = lower_copy(args.at("kind"));
    const auto spec = BUILD_SPECS.find(kind);
    if (spec == BUILD_SPECS.end()) {
        throw GameError("ARG", "key=kind");
    }
    const i64 count = static_cast<i64>(registry_.count_kind(kind));
    const i64 credits = spec->second.credits * (count + 1);
    const i64 alloy = spec->second.alloy * (count + 1);
    if (state_.credits < credits) {
        throw GameError("RESOURCE", "credits");
    }
    if (state_.alloy < alloy) {
        throw GameError("RESOURCE", "alloy");
    }
    save();
    const Structure& item = registry_.add(kind, 1);
    state_.credits -= credits;
    state_.alloy -= alloy;
    ++state_.built;
    journal_.record(state_.turn, "BUILD", "id=" + item.label());
    return {"OK BUILD id=" + item.label() + " kind=" + kind +
            " level=1 credits=" + to_string(state_.credits) +
            " alloy=" + to_string(state_.alloy)};
}

vector<string> OperationEngine::upgrade(const map<string, string>& args) {
    require_args(args, {"id"});
    ready();
    if (args.find("id") == args.end()) {
        throw GameError("ARG", "missing=id");
    }
    Structure* item = registry_.get(args.at("id"));
    if (item == nullptr) {
        throw GameError("NOT_FOUND", "id=" + upper_copy(args.at("id")));
    }
    if (item->level >= MAX_LEVEL) {
        throw GameError("LIMIT", "level");
    }
    const i64 credits = 90 + item->level * 70;
    const i64 alloy = 20 + item->level * 15;
    if (state_.credits < credits) {
        throw GameError("RESOURCE", "credits");
    }
    if (state_.alloy < alloy) {
        throw GameError("RESOURCE", "alloy");
    }
    save();
    ++item->level;
    state_.credits -= credits;
    state_.alloy -= alloy;
    ++state_.upgraded;
    journal_.record(state_.turn, "UPGRADE", "id=" + item->label());
    return {"OK UPGRADE id=" + item->label() + " level=" + to_string(item->level) +
            " credits=" + to_string(state_.credits) +
            " alloy=" + to_string(state_.alloy)};
}

void OperationEngine::one_tick() {
    i64 credit_gain = 0;
    i64 alloy_gain = 0;
    i64 food_gain = 0;
    i64 research_gain = 0;
    for (const Structure& item : registry_.items()) {
        if (item.kind == "solar") {
            credit_gain += static_cast<i64>(item.level + 4);
        } else if (item.kind == "extractor") {
            alloy_gain += static_cast<i64>(2 * item.level + 3);
            food_gain += 1 + (state_.planet == "terra" ? 1 : 0);
            if (state_.planet == "mars") {
                alloy_gain += 1;
            }
        } else if (item.kind == "lab") {
            research_gain += static_cast<i64>(item.level + 2);
            if (state_.planet == "europa") {
                research_gain += 1;
            }
        }
    }
    const i64 need = (state_.pop + 4) / 5;
    const i64 upkeep = static_cast<i64>(registry_.items().size()) * 2 + state_.pop / 10;
    const i64 capacity = registry_.capacity();
    const i64 available_food = state_.food + food_gain;
    const bool shortage = available_food < need;
    state_.credits = max<i64>(0, state_.credits + credit_gain - upkeep);
    state_.alloy += alloy_gain;
    state_.food = max<i64>(0, available_food - need);
    state_.research += research_gain;
    if (shortage) {
        state_.morale -= 300;
        ++state_.shortages;
    } else {
        state_.morale += 50;
    }
    const bool crowded = state_.pop > capacity;
    if (crowded) {
        state_.morale -= 250;
        ++state_.overcrowded;
    }
    state_.morale = max<i64>(0, min<i64>(10000, state_.morale));
    ++state_.turn;
    if (shortage || crowded || state_.morale < 3000) {
        ++state_.alerts;
    }
    if (shortage && state_.morale < 2000 && state_.pop > 0) {
        --state_.pop;
    } else if (capacity >= state_.pop + 1 && state_.food >= 20 &&
               state_.morale >= 5000 && state_.turn % 3 == 0) {
        ++state_.pop;
    }
}

vector<string> OperationEngine::step(const map<string, string>& args) {
    require_args(args, {"ticks"});
    ready();
    if (args.find("ticks") == args.end()) {
        throw GameError("ARG", "missing=ticks");
    }
    i64 ticks = 0;
    if (!parse_int(args.at("ticks"), 1, 50, ticks)) {
        throw GameError("BOUNDS", "key=ticks");
    }
    save();
    for (i64 index = 0; index < ticks; ++index) {
        one_tick();
    }
    journal_.record(state_.turn, "STEP", "ticks=" + to_string(ticks));
    return {"OK STEP ticks=" + to_string(ticks) +
            " turn=" + to_string(state_.turn) +
            " credits=" + to_string(state_.credits) +
            " alloy=" + to_string(state_.alloy) +
            " food=" + to_string(state_.food) +
            " research=" + to_string(state_.research) +
            " pop=" + to_string(state_.pop) +
            " morale=" + to_string(state_.morale)};
}

vector<string> OperationEngine::rollback(const map<string, string>& args) {
    require_args(args, {"steps"});
    ready();
    i64 steps = 1;
    if (args.find("steps") != args.end()) {
        if (!parse_int(args.at("steps"), 1, 100000, steps)) {
            throw GameError("BOUNDS", "key=steps");
        }
    }
    Snapshot snap;
    if (!journal_.rewind(static_cast<int>(steps), snap)) {
        throw GameError("EMPTY", "history");
    }
    load(snap);
    ++state_.rollbacks;
    journal_.record(state_.turn, "ROLLBACK", "steps=" + to_string(steps));
    return {"OK ROLLBACK steps=" + to_string(steps) +
            " turn=" + to_string(state_.turn) +
            " structures=" + to_string(registry_.items().size())};
}
