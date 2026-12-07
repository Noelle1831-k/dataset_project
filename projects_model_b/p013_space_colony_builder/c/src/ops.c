#include "common.h"
#include <stdarg.h>

static Reply make_ok(const char *format, ...) {
    Reply reply;
    reply.ok = 1;
    reply.code[0] = '\0';
    va_list args;
    va_start(args, format);
    vsnprintf(reply.text, REPLY_CAP, format, args);
    va_end(args);
    return reply;
}

static Reply make_err(const char *code) {
    Reply reply;
    reply.ok = 0;
    snprintf(reply.code, NAME_CAP, "%s", code);
    reply.text[0] = '\0';
    return reply;
}

void ops_init(OpsContext *ctx, Registry *reg, Journal *journal) {
    ctx->reg = reg;
    ctx->journal = journal;
}

Reply ops_found(OpsContext *ctx, const char *id, const char *planet) {
    if (reg_find(ctx->reg, id) != NULL) {
        return make_err("DUPLICATE");
    }
    if (dom_planet(planet) == NULL) {
        return make_err("PLANET");
    }
    Colony colony;
    dom_create(&colony, id, planet);
    if (!reg_add(ctx->reg, &colony)) {
        return make_err("ARG");
    }
    return make_ok("FOUND id=%s planet=%s tick=0 score=%" PRId64,
                   id, planet, dom_score(&colony));
}

Reply ops_build(OpsContext *ctx, const char *id, const char *kind) {
    Colony *colony = reg_find(ctx->reg, id);
    const StructureInfo *base = dom_base(kind);
    if (colony == NULL) {
        return make_err("NOT_FOUND");
    }
    if (base == NULL) {
        return make_err("STRUCTURE");
    }
    int64_t current = dom_structure_level(colony, kind);
    if (current >= 5) {
        return make_err("MAX_LEVEL");
    }
    int64_t credits = base->credits * (current + 1);
    int64_t minerals = base->minerals * (current + 1);
    if (colony->credits < credits || colony->minerals < minerals) {
        return make_err("RESOURCES");
    }
    jrn_record(ctx->journal, colony);
    colony->credits -= credits;
    colony->minerals -= minerals;
    int index = dom_structure_index(colony, kind);
    if (index < 0) {
        if (colony->nstruct >= STRUCT_CAP) {
            return make_err("ARG");
        }
        index = colony->nstruct;
        snprintf(colony->structures[index].type, NAME_CAP, "%s", kind);
        colony->structures[index].level = 1;
        colony->nstruct++;
    } else {
        colony->structures[index].level++;
    }
    if (!dom_invariants(colony)) {
        return make_err("ARG");
    }
    return make_ok("BUILD id=%s structure=%s level=%" PRId64 " credits=%" PRId64
                   " minerals=%" PRId64, id, kind, current + 1,
                   colony->credits, colony->minerals);
}

Reply ops_advance(OpsContext *ctx, const char *id, int64_t ticks) {
    Colony *colony = reg_find(ctx->reg, id);
    if (colony == NULL) {
        return make_err("NOT_FOUND");
    }
    jrn_record(ctx->journal, colony);
    const PlanetInfo *planet = dom_planet(colony->planet);
    int64_t bonus = planet == NULL ? 0 : planet->mineral;
    for (int64_t step = 0; step < ticks; step++) {
        int64_t pop = colony->pop;
        int64_t farm = dom_structure_level(colony, "farm");
        int64_t habitat = dom_structure_level(colony, "habitat");
        int64_t extractor = dom_structure_level(colony, "extractor");
        int64_t lab = dom_structure_level(colony, "lab");
        int64_t solar = dom_structure_level(colony, "solar");
        colony->food += farm * 8 - pop / 10;
        colony->oxygen += habitat * 5 - pop / 12;
        colony->minerals += extractor * (8 + bonus);
        colony->credits += solar * 12 + pop / 10;
        colony->research += lab * 6 + pop / 25;
        if (colony->food < 0) {
            colony->food = 0;
            colony->pop = colony->pop > 2 ? colony->pop - 2 : 0;
        }
        if (colony->oxygen < 0) {
            colony->oxygen = 0;
            colony->pop = colony->pop > 2 ? colony->pop - 2 : 0;
        }
        int64_t capacity = dom_capacity(colony);
        if (colony->food >= 6 && colony->oxygen >= 6 && colony->pop < capacity) {
            int64_t next = colony->pop + 2;
            colony->pop = next < capacity ? next : capacity;
        }
        colony->tick++;
    }
    if (!dom_invariants(colony)) {
        return make_err("ARG");
    }
    return make_ok("ADVANCE id=%s ticks=%" PRId64 " tick=%" PRId64 " pop=%" PRId64
                   " food=%" PRId64 " oxygen=%" PRId64 " score=%" PRId64,
                   id, ticks, colony->tick, colony->pop, colony->food,
                   colony->oxygen, dom_score(colony));
}

Reply ops_demolish(OpsContext *ctx, const char *id, const char *kind) {
    Colony *colony = reg_find(ctx->reg, id);
    const StructureInfo *base = dom_base(kind);
    if (colony == NULL) {
        return make_err("NOT_FOUND");
    }
    int index = dom_structure_index(colony, kind);
    if (base == NULL || index < 0) {
        return make_err("NOT_FOUND");
    }
    int64_t level = colony->structures[index].level;
    int64_t refund_credits = base->credits * level / 2;
    int64_t refund_minerals = base->minerals * level / 4;
    jrn_record(ctx->journal, colony);
    colony->credits += refund_credits;
    colony->minerals += refund_minerals;
    colony->structures[index].level--;
    if (colony->structures[index].level == 0) {
        for (int i = index; i < colony->nstruct - 1; i++) {
            colony->structures[i] = colony->structures[i + 1];
        }
        colony->nstruct--;
    }
    return make_ok("DEMOLISH id=%s structure=%s level=%" PRId64 " credits=%" PRId64
                   " minerals=%" PRId64, id, kind, level - 1,
                   colony->credits, colony->minerals);
}

Reply ops_undo(OpsContext *ctx, const char *id) {
    if (reg_find(ctx->reg, id) == NULL) {
        return make_err("NOT_FOUND");
    }
    Colony restored;
    if (!jrn_undo(ctx->journal, ctx->reg, id, &restored)) {
        return make_err("EMPTY");
    }
    return make_ok("UNDO id=%s tick=%" PRId64 " score=%" PRId64,
                   id, restored.tick, dom_score(&restored));
}
