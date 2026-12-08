#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> ORDER = {"reef", "cave", "wreck"};
static const vector<SiteProfile> PROFILES = {{10, 8, 2}, {30, 15, 4}, {50, 22, 7}};
static const vector<string> KINDS = {"coin", "pearl", "amphora", "idol", "chart", "gem"};

const SiteProfile *engine::site_profile(const string &site) {
    for (size_t i = 0; i < ORDER.size(); ++i) {
        if (ORDER[i] == site) { return &PROFILES[i]; }
    }
    return nullptr;
}

Expedition engine::create_expedition(i64 capacity, i64 oxygen, const Expedition *previous) {
    Expedition state;
    state.capacity = capacity;
    state.oxygen = oxygen;
    state.initialized = true;
    if (previous != nullptr) {
        state.runs = previous->runs;
        state.next_run = previous->next_run;
    }
    return state;
}

Artifact engine::make_artifact(Expedition &state, const string &site) {
    int index = 0;
    for (size_t i = 0; i < ORDER.size(); ++i) { if (ORDER[i] == site) { index = static_cast<int>(i); } }
    i64 variant = (state.turn * 7 + state.dives * 11 + index * 13) % 6;
    const SiteProfile *profile = site_profile(site);
    Artifact artifact;
    artifact.id = static_cast<int>(state.finds.size()) + 1;
    artifact.kind = KINDS[static_cast<size_t>(variant)];
    artifact.site = site;
    artifact.weight = profile->base_weight + variant % 3;
    artifact.value = profile->depth * 2 + variant * 13 + state.turn * 7 + index * 5;
    artifact.turn = state.turn;
    artifact.hazard = (state.turn + state.dives + index) % 5 == 0;
    return artifact;
}
