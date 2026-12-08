#include "common.h"

static const char *SITE_NAMES[3] = {"reef", "cave", "wreck"};
static const SiteProfile SITE_DATA[3] = {{10, 8, 2}, {30, 15, 4}, {50, 22, 7}};
static const char *KIND_NAMES[6] = {"coin", "pearl", "amphora", "idol", "chart", "gem"};

const SiteProfile *dom_site_profile(const char *site) {
    for (int i = 0; i < 3; i++) {
        if (strcmp(SITE_NAMES[i], site) == 0) { return &SITE_DATA[i]; }
    }
    return NULL;
}

void dom_create_expedition(Expedition *out, int64_t capacity, int64_t oxygen,
                           const Expedition *previous) {
    memset(out, 0, sizeof(*out));
    out->capacity = capacity;
    out->oxygen = oxygen;
    snprintf(out->status, sizeof(out->status), "%s", "ready");
    snprintf(out->site, sizeof(out->site), "%s", "none");
    out->next_run = 1;
    out->initialized = 1;
    if (previous != NULL) {
        memcpy(out->runs, previous->runs, sizeof(RunRecord) * (size_t)previous->run_count);
        out->run_count = previous->run_count;
        out->next_run = previous->next_run;
    }
}

Artifact dom_make_artifact(const Expedition *state, const char *site) {
    int index = 0;
    for (int i = 0; i < 3; i++) { if (strcmp(SITE_NAMES[i], site) == 0) { index = i; } }
    int64_t variant = (state->turn * 7 + state->dives * 11 + index * 13) % 6;
    const SiteProfile *profile = &SITE_DATA[index];
    Artifact artifact;
    memset(&artifact, 0, sizeof(artifact));
    artifact.id = state->find_count + 1;
    snprintf(artifact.kind, sizeof(artifact.kind), "%s", KIND_NAMES[variant]);
    snprintf(artifact.site, sizeof(artifact.site), "%s", site);
    artifact.weight = profile->base_weight + variant % 3;
    artifact.value = profile->depth * 2 + variant * 13 + state->turn * 7 + index * 5;
    artifact.turn = state->turn;
    artifact.hazard = (state->turn + state->dives + index) % 5 == 0;
    return artifact;
}
