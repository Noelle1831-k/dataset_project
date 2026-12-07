#include "common.h"

void met_render(const OperationEngine *engine, LineBuffer *out) {
    const ColonyState *state = &engine->state;
    const Registry *reg = &engine->registry;
    i64 total_levels = 0;
    const Structure *best = NULL;
    for (int index = 0; index < reg->count; index++) {
        const Structure *item = &reg->items[index];
        total_levels += item->level;
        if (best == NULL || item->level > best->level ||
            (item->level == best->level && item->id < best->id)) {
            best = item;
        }
    }
    const i64 count = (i64)reg->count;
    const i64 avg_bp = count > 0 ? total_levels * 10000 / count : 0;
    char top[16] = "-";
    if (best != NULL) {
        dom_label(best, top, sizeof(top));
    }
    lines_add(out, "COLONY name=%s planet=%s turn=%d",
              state->name, state->planet, state->turn);
    lines_add(out, "RES credits=%lld alloy=%lld food=%lld research=%lld",
              (long long)state->credits, (long long)state->alloy,
              (long long)state->food, (long long)state->research);
    lines_add(out, "POP population=%lld capacity=%lld morale=%lld food_need=%lld",
              (long long)state->pop, (long long)reg_capacity(reg),
              (long long)state->morale, (long long)((state->pop + 4) / 5));
    lines_add(out, "METRICS structures=%lld total_levels=%lld avg_level_bp=%lld built=%d upgraded=%d rollbacks=%d alerts=%d shortages=%d overcrowded=%d top=%s",
              (long long)count, (long long)total_levels, (long long)avg_bp,
              state->built, state->upgraded, state->rollbacks, state->alerts,
              state->shortages, state->overcrowded, top);
    lines_add(out, "HISTORY count=%lld", (long long)jrn_event_count(&engine->journal));
    Event recent[3];
    const int recent_count = jrn_recent(&engine->journal, recent, 3);
    for (int index = 0; index < recent_count; index++) {
        lines_add(out, "EVENT seq=%lld turn=%d action=%s detail=%s",
                  (long long)recent[index].seq, recent[index].turn,
                  recent[index].action, recent[index].detail);
    }
}
