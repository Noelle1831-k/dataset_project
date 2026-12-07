#include "common.h"

static bool valid_id(const char *id)
{
    const size_t length = strlen(id);
    if (length == 0 || length >= MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const char letter = id[index];
        const bool alpha = (letter >= 'A' && letter <= 'Z') ||
                           (letter >= 'a' && letter <= 'z');
        const bool digit = letter >= '0' && letter <= '9';
        if (!alpha && !digit && letter != '_' && letter != '-') {
            return false;
        }
    }
    return true;
}

StatusCode dom_instrument(const char *raw, int *instrument)
{
    if (strcmp(raw, "drum") == 0) {
        *instrument = INST_DRUM;
    } else if (strcmp(raw, "bass") == 0) {
        *instrument = INST_BASS;
    } else if (strcmp(raw, "synth") == 0) {
        *instrument = INST_SYNTH;
    } else if (strcmp(raw, "pad") == 0) {
        *instrument = INST_PAD;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

const char *dom_name(int instrument)
{
    switch (instrument) {
    case INST_DRUM: return "drum";
    case INST_BASS: return "bass";
    case INST_SYNTH: return "synth";
    case INST_PAD: return "pad";
    default: return "invalid";
    }
}

bool dom_valid_tempo(int64_t tempo)
{
    return tempo >= 40 && tempo <= 240;
}

bool dom_valid_steps(int64_t steps)
{
    return steps >= 4 && steps <= 64 && steps % 4 == 0;
}

StatusCode dom_build(const char *id, const char *instrument, int64_t tempo,
                     int64_t steps, Loop *out)
{
    int kind = 0;
    if (!valid_id(id)) {
        return ST_BAD_ARG;
    }
    if (dom_instrument(instrument, &kind) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!dom_valid_tempo(tempo) || !dom_valid_steps(steps)) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    out->instrument = kind;
    out->tempo = (int)tempo;
    out->steps = (int)steps;
    for (int index = 0; index < out->steps; ++index) {
        out->notes[index] = -1;
    }
    return ST_OK;
}

int dom_hits(const Loop *loop)
{
    int total = 0;
    for (int index = 0; index < loop->steps; ++index) {
        if (loop->notes[index] >= 0) {
            ++total;
        }
    }
    return total;
}

int64_t dom_density(const Loop *loop)
{
    return loop->steps == 0 ? 0 : (int64_t)dom_hits(loop) * 10000 / loop->steps;
}

int64_t dom_energy(const Loop *loop)
{
    int64_t total = 0;
    for (int index = 0; index < loop->steps; ++index) {
        total += loop->vels[index];
    }
    return total;
}

void dom_resize(Loop *loop, int tempo, int steps)
{
    int notes[MAX_STEPS];
    int vels[MAX_STEPS];
    for (int index = 0; index < steps; ++index) {
        notes[index] = -1;
        vels[index] = 0;
    }
    const int keep = loop->steps < steps ? loop->steps : steps;
    for (int index = 0; index < keep; ++index) {
        notes[index] = loop->notes[index];
        vels[index] = loop->vels[index];
    }
    loop->tempo = tempo;
    loop->steps = steps;
    for (int index = 0; index < steps; ++index) {
        loop->notes[index] = notes[index];
        loop->vels[index] = vels[index];
    }
}
