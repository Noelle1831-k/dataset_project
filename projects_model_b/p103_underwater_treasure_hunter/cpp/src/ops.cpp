#include "common.hpp"
using namespace std;
using namespace engine;

Operations::Operations(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Expedition &Operations::state() { return state_; }

void Operations::bind(Expedition state) {
    state_ = std::move(state);
    registry_.bind(&state_);
}

vector<string> Operations::init(const vector<string> &args) {
    ParseResult parsed = parse_kv(args);
    if (!parsed.ok) { return {"ERR ARG " + parsed.bad}; }
    string extra = reject_extra(parsed.fields, {"capacity", "oxygen"});
    if (!extra.empty()) { return {"ERR ARG " + extra}; }
    i64 capacity = 0, oxygen = 0;
    bool cap_ok = field_int(parsed.fields, "capacity", 60, 1, 500, capacity);
    bool ox_ok = field_int(parsed.fields, "oxygen", 100, 1, 200, oxygen);
    if (!cap_ok || !ox_ok) { return {"ERR ARG capacity/oxygen"}; }
    Expedition previous = state_;
    bind(create_expedition(capacity, oxygen, &previous));
    journal_.clear();
    return {"OK INIT capacity=" + to_string(capacity) + " oxygen=" + to_string(oxygen) +
            " runs=" + to_string(previous.runs.size())};
}

vector<string> Operations::dive(const vector<string> &args) {
    if (!state_.initialized) { return {"ERR INIT"}; }
    ParseResult parsed = parse_kv(args);
    if (!parsed.ok || parsed.fields.size() != 1 || parsed.fields.count("site") == 0) {
        return {"ERR ARG " + (parsed.bad.empty() ? "site" : parsed.bad)};
    }
    string site = parsed.fields.at("site");
    const SiteProfile *profile = site_profile(site);
    if (profile == nullptr) { return {"ERR SITE " + site}; }
    if (state_.status == STATUS_SURFACED) { return {"ERR STATE surfaced"}; }
    if (state_.oxygen < profile->oxygen) {
        return {"ERR OXYGEN needed=" + to_string(profile->oxygen) +
                " available=" + to_string(state_.oxygen)};
    }
    journal_.record(state_);
    state_.turn += 1; state_.dives += 1; state_.site = site; state_.depth = profile->depth;
    state_.oxygen -= profile->oxygen; state_.status = STATUS_DIVING;
    Artifact artifact = make_artifact(state_, site);
    Artifact &stored = registry_.add(artifact);
    if (stored.hazard) { state_.oxygen = max<i64>(0, state_.oxygen - 10); }
    return {"OK DIVE turn=" + to_string(state_.turn) + " site=" + site +
            " depth=" + to_string(profile->depth) + " oxygen=" + to_string(state_.oxygen),
            "FIND id=" + to_string(stored.id) + " type=" + stored.kind + " weight=" +
            to_string(stored.weight) + " value=" + to_string(stored.value) + " hazard=" +
            (stored.hazard ? "current" : "none")};
}

vector<string> Operations::collect(const vector<string> &args) {
    if (!state_.initialized) { return {"ERR INIT"}; }
    ParseResult parsed = parse_kv(args);
    if (!parsed.ok || parsed.fields.size() != 1 || parsed.fields.count("id") == 0) {
        return {"ERR ARG " + (parsed.bad.empty() ? "id" : parsed.bad)};
    }
    i64 id = 0;
    if (!field_int(parsed.fields, "id", -1, 1, 1000000, id)) { return {"ERR ARG id"}; }
    if (state_.status != STATUS_DIVING) { return {"ERR STATE not-diving"}; }
    Artifact *artifact = registry_.find(static_cast<int>(id));
    if (artifact == nullptr) { return {"ERR ID " + to_string(id)}; }
    if (artifact->collected) { return {"ERR COLLECTED id=" + to_string(id)}; }
    i64 free = state_.capacity - state_.cargo_weight;
    if (artifact->weight > free) {
        return {"ERR CAPACITY id=" + to_string(id) + " weight=" + to_string(artifact->weight) +
                " free=" + to_string(free)};
    }
    journal_.record(state_);
    registry_.collect(*artifact);
    return {"OK COLLECT id=" + to_string(id) + " cargo_count=" + to_string(state_.cargo_count) +
            " cargo_weight=" + to_string(state_.cargo_weight) + " cargo_value=" +
            to_string(state_.cargo_value)};
}

vector<string> Operations::surface(const vector<string> &args) {
    if (!state_.initialized) { return {"ERR INIT"}; }
    if (!args.empty()) { return {"ERR ARG surface"}; }
    if (state_.status != STATUS_DIVING || state_.dives == 0) { return {"ERR STATE no-dive"}; }
    journal_.record(state_);
    i64 score = state_.cargo_value + state_.cargo_weight * 3 + state_.dives * 5;
    int run = state_.next_run;
    registry_.archive({run, score, state_.cargo_count, state_.cargo_weight, state_.turn});
    state_.next_run += 1; state_.status = STATUS_SURFACED;
    return {"OK SURFACE run=" + to_string(run) + " score=" + to_string(score) +
            " cargo=" + to_string(state_.cargo_count) + " weight=" + to_string(state_.cargo_weight) +
            " turns=" + to_string(state_.turn)};
}

vector<string> Operations::rollback(const vector<string> &args) {
    if (!state_.initialized) { return {"ERR INIT"}; }
    ParseResult parsed = parse_kv(args);
    if (!parsed.ok) { return {"ERR ARG " + parsed.bad}; }
    string extra = reject_extra(parsed.fields, {"steps"});
    if (!extra.empty()) { return {"ERR ARG " + extra}; }
    i64 steps = 0;
    if (!field_int(parsed.fields, "steps", 1, 1, 50, steps)) { return {"ERR ARG steps"}; }
    Expedition target;
    int outcome = journal_.restore(static_cast<int>(steps), target);
    if (outcome == 1) { return {"ERR EMPTY"}; }
    if (outcome == 2) { return {"ERR STEPS steps=" + to_string(steps) + " available=" +
                                to_string(journal_.size())}; }
    bind(target);
    return {"OK ROLLBACK steps=" + to_string(steps) + " turn=" + to_string(state_.turn) +
            " status=" + state_.status + " dives=" + to_string(state_.dives)};
}
