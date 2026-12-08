#include "common.h"

static const char *sounds[] = {"kick", "snare", "hat", "clap", "tom"};

bool dom_sound_valid(const char *sound) {
    for (int index = 0; index < 5; ++index) {
        if (strcmp(sound, sounds[index]) == 0) return true;
    }
    return false;
}

StatusCode dom_build_pattern(Pattern *pattern, const char *ident, const char *sound,
                             int steps, int velocity) {
    if (!dom_sound_valid(sound)) return ST_BAD_CHOICE;
    if (steps < 8 || steps > 64) return ST_RANGE;
    if (velocity < 1 || velocity > 127) return ST_RANGE;
    memset(pattern, 0, sizeof(*pattern));
    snprintf(pattern->ident, ID_CAP, "%s", ident);
    snprintf(pattern->sound, SOUND_CAP, "%s", sound);
    pattern->steps = steps;
    pattern->default_velocity = velocity;
    return ST_OK;
}

StatusCode dom_validated_step(const Pattern *pattern, int step) {
    return (step < 0 || step >= pattern->steps) ? ST_RANGE : ST_OK;
}

void dom_place(Pattern *pattern, int step, int velocity) {
    if (!pattern->present[step]) pattern->hits += 1;
    else pattern->velocity_sum -= pattern->velocity[step];
    pattern->present[step] = 1;
    pattern->velocity[step] = velocity;
    pattern->velocity_sum += velocity;
}

StatusCode dom_clear(Pattern *pattern, int step) {
    if (!pattern->present[step]) return ST_EMPTY_STEP;
    pattern->present[step] = 0;
    pattern->velocity_sum -= pattern->velocity[step];
    pattern->hits -= 1;
    return ST_OK;
}

int dom_hits(const Pattern *pattern) { return pattern->hits; }
int dom_velocity_sum(const Pattern *pattern) { return pattern->velocity_sum; }

int dom_avg_velocity(const Pattern *pattern) {
    return pattern->hits == 0 ? 0 : pattern->velocity_sum / pattern->hits;
}

int dom_density(const Pattern *pattern) {
    return pattern->steps == 0 ? 0 : pattern->hits * 10000 / pattern->steps;
}

int dom_energy(const Pattern *pattern, const Config *config) {
    return dom_density(pattern) + dom_avg_velocity(pattern) * 10 + config->swing * 2 +
           config->bpm / 10;
}

void dom_inspect(const Pattern *pattern, char *out, size_t cap) {
    int first = -1;
    int last = -1;
    for (int step = 0; step < pattern->steps; ++step) {
        if (!pattern->present[step]) continue;
        if (first < 0) first = step;
        last = step;
    }
    snprintf(out, cap,
             "PATTERN id=%s sound=%s steps=%d hits=%d density=%d velocity=%d "
             "min_step=%d max_step=%d",
             pattern->ident, pattern->sound, pattern->steps, dom_hits(pattern),
             dom_density(pattern), dom_avg_velocity(pattern), first, last);
}
