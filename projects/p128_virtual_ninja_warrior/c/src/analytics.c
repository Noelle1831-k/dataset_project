#include "app.h"

Summary summarize(const GameState *state) {
    Enemy living[MAX_ENEMIES];
    int count = 0;
    collect_alive(state, living, &count);
    Summary summary;
    summary.alive = count;
    summary.threat_total = 0;
    summary.avg_hp = 0;
    summary.max_threat = 0;
    int hp_total = 0;
    for (int index = 0; index < count; index += 1) {
        summary.threat_total += living[index].threat;
        hp_total += living[index].hp;
        if (living[index].threat > summary.max_threat) {
            summary.max_threat = living[index].threat;
        }
    }
    if (count > 0) {
        summary.avg_hp = hp_total / count;
    }
    return summary;
}

void stats_line(const GameState *state, char *out, size_t cap) {
    Summary summary = summarize(state);
    snprintf(out, cap,
             "STATS level=%d alive=%d defeated=%d threat_total=%d avg_hp=%d "
             "max_threat=%d score=%d energy=%d stealth=%d pos=%d",
             state->level, summary.alive, state->defeated, summary.threat_total,
             summary.avg_hp, summary.max_threat, state->score, state->energy,
             state->stealth, state->position);
}

void state_line(const GameState *state, char *out, size_t cap) {
    Summary summary = summarize(state);
    snprintf(out, cap,
             "STATE level=%d tick=%d pos=%d/%d energy=%d/%d stealth=%d score=%d "
             "alive=%d defeated=%d down=%d history=%d",
             state->level, state->tick, state->position, rooms_for(state->level),
             state->energy, state->max_energy, state->stealth, state->score,
             summary.alive, state->defeated, state->down, history_depth(state));
}
