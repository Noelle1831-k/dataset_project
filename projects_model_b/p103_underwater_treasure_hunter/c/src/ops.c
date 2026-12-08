#include "common.h"

static const char *field_value(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->count; i++) {
        if (strcmp(parsed->items[i].key, key) == 0) { return parsed->items[i].value; }
    }
    return NULL;
}

void ops_init(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    Parsed parsed = lex_parse_fields(tokens, 0, count);
    if (!parsed.ok) { met_add(out, "ERR ARG %s", parsed.bad); return; }
    static const char *allowed[] = {"capacity", "oxygen"};
    const char *extra = lex_extra(&parsed, allowed, 2);
    if (extra != NULL) { met_add(out, "ERR ARG %s", extra); return; }
    int64_t capacity = 0, oxygen = 0;
    if (!lex_field_int(&parsed, "capacity", 60, 1, 500, &capacity) ||
        !lex_field_int(&parsed, "oxygen", 100, 1, 200, &oxygen)) {
        met_add(out, "ERR ARG capacity/oxygen"); return;
    }
    Expedition previous = ops->state;
    dom_create_expedition(&ops->state, capacity, oxygen, &previous);
    reg_bind(ops->registry, &ops->state);
    jrn_clear(ops->journal);
    met_add(out, "OK INIT capacity=%" PRId64 " oxygen=%" PRId64 " runs=%d",
            capacity, oxygen, previous.run_count);
}

void ops_dive(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    if (!ops->state.initialized) { met_add(out, "ERR INIT"); return; }
    Parsed parsed = lex_parse_fields(tokens, 0, count);
    const char *site = parsed.ok && parsed.count == 1 ? field_value(&parsed, "site") : NULL;
    if (!parsed.ok || site == NULL) {
        met_add(out, "ERR ARG %s", parsed.bad != NULL ? parsed.bad : "site"); return;
    }
    const SiteProfile *profile = dom_site_profile(site);
    if (profile == NULL) { met_add(out, "ERR SITE %s", site); return; }
    if (strcmp(ops->state.status, "surfaced") == 0) { met_add(out, "ERR STATE surfaced"); return; }
    if (ops->state.oxygen < profile->oxygen) {
        met_add(out, "ERR OXYGEN needed=%" PRId64 " available=%" PRId64,
                profile->oxygen, ops->state.oxygen); return;
    }
    jrn_record(ops->journal, &ops->state);
    ops->state.turn++;
    ops->state.dives++;
    snprintf(ops->state.site, sizeof(ops->state.site), "%s", site);
    ops->state.depth = profile->depth;
    ops->state.oxygen -= profile->oxygen;
    snprintf(ops->state.status, sizeof(ops->state.status), "%s", "diving");
    Artifact artifact = dom_make_artifact(&ops->state, site);
    Artifact *stored = reg_add(ops->registry, &artifact);
    if (stored == NULL) { met_add(out, "ERR STATE capacity"); return; }
    if (stored->hazard) {
        ops->state.oxygen = ops->state.oxygen >= 10 ? ops->state.oxygen - 10 : 0;
    }
    met_add(out, "OK DIVE turn=%" PRId64 " site=%s depth=%" PRId64 " oxygen=%" PRId64,
            ops->state.turn, site, profile->depth, ops->state.oxygen);
    met_add(out, "FIND id=%d type=%s weight=%" PRId64 " value=%" PRId64 " hazard=%s",
            stored->id, stored->kind, stored->weight, stored->value,
            stored->hazard ? "current" : "none");
}

void ops_collect(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    if (!ops->state.initialized) { met_add(out, "ERR INIT"); return; }
    Parsed parsed = lex_parse_fields(tokens, 0, count);
    int64_t id = 0;
    if (!parsed.ok || parsed.count != 1 || field_value(&parsed, "id") == NULL ||
        !lex_field_int(&parsed, "id", -1, 1, 1000000, &id)) {
        met_add(out, "ERR ARG id"); return;
    }
    if (strcmp(ops->state.status, "diving") != 0) { met_add(out, "ERR STATE not-diving"); return; }
    Artifact *artifact = reg_find(ops->registry, (int)id);
    if (artifact == NULL) { met_add(out, "ERR ID %" PRId64, id); return; }
    if (artifact->collected) { met_add(out, "ERR COLLECTED id=%" PRId64, id); return; }
    int64_t free_space = ops->state.capacity - ops->state.cargo_weight;
    if (artifact->weight > free_space) {
        met_add(out, "ERR CAPACITY id=%" PRId64 " weight=%" PRId64 " free=%" PRId64,
                id, artifact->weight, free_space); return;
    }
    jrn_record(ops->journal, &ops->state);
    reg_collect(ops->registry, artifact);
    met_add(out, "OK COLLECT id=%" PRId64 " cargo_count=%" PRId64 " cargo_weight=%" PRId64
            " cargo_value=%" PRId64, id, ops->state.cargo_count,
            ops->state.cargo_weight, ops->state.cargo_value);
}

void ops_surface(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    (void)tokens;
    if (!ops->state.initialized) { met_add(out, "ERR INIT"); return; }
    if (count != 0) { met_add(out, "ERR ARG surface"); return; }
    if (strcmp(ops->state.status, "diving") != 0 || ops->state.dives == 0) {
        met_add(out, "ERR STATE no-dive"); return;
    }
    jrn_record(ops->journal, &ops->state);
    int64_t score = ops->state.cargo_value + ops->state.cargo_weight * 3 + ops->state.dives * 5;
    RunRecord run = {ops->state.next_run, score, ops->state.cargo_count,
                     ops->state.cargo_weight, ops->state.turn};
    reg_archive(ops->registry, &run);
    ops->state.next_run++;
    snprintf(ops->state.status, sizeof(ops->state.status), "%s", "surfaced");
    met_add(out, "OK SURFACE run=%d score=%" PRId64 " cargo=%" PRId64 " weight=%" PRId64
            " turns=%" PRId64, run.run, score, run.cargo, run.weight, run.turns);
}

void ops_rollback(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    if (!ops->state.initialized) { met_add(out, "ERR INIT"); return; }
    Parsed parsed = lex_parse_fields(tokens, 0, count);
    if (!parsed.ok) { met_add(out, "ERR ARG %s", parsed.bad); return; }
    static const char *allowed[] = {"steps"};
    const char *extra = lex_extra(&parsed, allowed, 1);
    if (extra != NULL) { met_add(out, "ERR ARG %s", extra); return; }
    int64_t steps = 0;
    if (!lex_field_int(&parsed, "steps", 1, 1, 50, &steps)) {
        met_add(out, "ERR ARG steps"); return;
    }
    Expedition target;
    int status = jrn_restore(ops->journal, (int)steps, &target);
    if (status == ST_EMPTY) { met_add(out, "ERR EMPTY"); return; }
    if (status == ST_STEPS) {
        met_add(out, "ERR STEPS steps=%" PRId64 " available=%d", steps, ops->journal->count); return;
    }
    ops->state = target;
    reg_bind(ops->registry, &ops->state);
    met_add(out, "OK ROLLBACK steps=%" PRId64 " turn=%" PRId64 " status=%s dives=%" PRId64,
            steps, ops->state.turn, ops->state.status, ops->state.dives);
}
