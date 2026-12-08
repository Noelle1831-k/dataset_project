#include "common.h"

static const char *const kCreateKeys[] = {"id", "name", "species", "head", "body",
    "wings", "tail", "pattern", "hue"};
static const char *const kEvolveKeys[] = {"id", "part"};
static const char *const kRemoveKeys[] = {"id"};
static const char *const kRollbackKeys[] = {"steps"};

ErrCode ops_create(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *cid = NULL;
    const char *name = NULL;
    const char *species = NULL;
    int64_t head = 0, body = 0, wings = 0, tail = 0, pattern = 0, hue = 0;
    Creature creature;
    ErrCode code = lex_require_keys(line, kCreateKeys, 9);
    if (code != ERR_NONE) return code;
    if ((code = lex_demand_text(line, "id", &cid)) != ERR_NONE) return code;
    if ((code = lex_demand_text(line, "name", &name)) != ERR_NONE) return code;
    if ((code = lex_demand_text(line, "species", &species)) != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "head", TIER_MIN, TIER_MAX, &head)) != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "body", TIER_MIN, TIER_MAX, &body)) != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "wings", TIER_MIN, TIER_MAX, &wings)) != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "tail", TIER_MIN, TIER_MAX, &tail)) != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "pattern", 0, PATTERN_MAX, &pattern)) != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "hue", 0, HUE_MAX, &hue)) != ERR_NONE) return code;
    if (!lex_token_ok(cid) || !lex_token_ok(name) || !dom_species_known(species)) {
        return ERR_ARG;
    }
    if (reg_has(engine->registry, cid)) return ERR_DUP;
    if (reg_full(engine->registry)) return ERR_FULL;
    memset(&creature, 0, sizeof(creature));
    snprintf(creature.cid, NAME_LEN, "%s", cid);
    snprintf(creature.name, NAME_LEN, "%s", name);
    snprintf(creature.species, NAME_LEN, "%s", species);
    creature.head = head;
    creature.body = body;
    creature.wings = wings;
    creature.tail = tail;
    creature.pattern = pattern;
    creature.hue = hue;
    creature.gen = 1;
    jrn_record(engine->journal, &(Snapshot){0});
    reg_snapshot(engine->registry, &engine->journal->entries[engine->journal->depth - 1]);
    reg_add(engine->registry, &creature);
    snprintf(out, cap, "OK CREATE id=%s score=%" PRId64, cid, dom_score(&creature));
    return ERR_NONE;
}

ErrCode ops_evolve(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *cid = NULL;
    const char *part = NULL;
    Creature *creature = NULL;
    ErrCode code = lex_require_keys(line, kEvolveKeys, 2);
    if (code != ERR_NONE) return code;
    if ((code = lex_demand_text(line, "id", &cid)) != ERR_NONE) return code;
    if ((code = lex_demand_text(line, "part", &part)) != ERR_NONE) return code;
    if (!lex_token_ok(cid) || !dom_part_known(part)) return ERR_ARG;
    creature = reg_find(engine->registry, cid);
    if (creature == NULL) return ERR_NOTFOUND;
    if (dom_part_tier(creature, part) >= TIER_MAX) return ERR_RANGE;
    jrn_record(engine->journal, &(Snapshot){0});
    reg_snapshot(engine->registry, &engine->journal->entries[engine->journal->depth - 1]);
    dom_raise_tier(creature, part);
    snprintf(out, cap, "OK EVOLVE id=%s part=%s tier=%" PRId64 " score=%" PRId64,
             cid, part, dom_part_tier(creature, part), dom_score(creature));
    return ERR_NONE;
}

ErrCode ops_remove(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *cid = NULL;
    ErrCode code = lex_require_keys(line, kRemoveKeys, 1);
    if (code != ERR_NONE) return code;
    if ((code = lex_demand_text(line, "id", &cid)) != ERR_NONE) return code;
    if (!lex_token_ok(cid)) return ERR_ARG;
    if (!reg_has(engine->registry, cid)) return ERR_NOTFOUND;
    jrn_record(engine->journal, &(Snapshot){0});
    reg_snapshot(engine->registry, &engine->journal->entries[engine->journal->depth - 1]);
    reg_remove(engine->registry, cid);
    snprintf(out, cap, "OK REMOVE id=%s", cid);
    return ERR_NONE;
}

ErrCode ops_rollback(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    int64_t steps = 0;
    int undone = 0;
    ErrCode code = lex_require_keys(line, kRollbackKeys, 1);
    if (code != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "steps", 1, JOURNAL_DEPTH, &steps)) != ERR_NONE) return code;
    undone = jrn_undo(engine->journal, engine->registry, steps);
    snprintf(out, cap, "OK ROLLBACK undone=%d remaining=%d", undone, jrn_depth(engine->journal));
    return ERR_NONE;
}
