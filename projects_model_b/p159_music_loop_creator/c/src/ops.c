#include "common.h"

StatusCode ops_define(Context *context, const char *id, const char *instrument,
                      int64_t tempo, int64_t steps)
{
    Loop loop;
    StatusCode status = dom_build(id, instrument, tempo, steps, &loop);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_add(context, &loop)) {
        return ST_DUPLICATE;
    }
    printf("OK DEFINE %s instrument=%s tempo=%d steps=%d hits=0\n",
           loop.id, dom_name(loop.instrument), loop.tempo, loop.steps);
    return ST_OK;
}

StatusCode ops_place(Context *context, const char *id, int64_t step,
                     int64_t note, int64_t vel)
{
    Loop *loop = reg_find(context, id);
    if (loop == NULL) {
        return ST_NOT_FOUND;
    }
    if (step < 0 || step >= loop->steps || note < 0 || note > 127 ||
        vel < 1 || vel > 127) {
        return ST_RANGE;
    }
    loop->notes[step] = (int)note;
    loop->vels[step] = (int)vel;
    printf("OK PLACE %s step=%" PRId64 " note=%" PRId64 " vel=%" PRId64
           " hits=%d\n", loop->id, step, note, vel, dom_hits(loop));
    return ST_OK;
}

StatusCode ops_clear(Context *context, const char *id, int64_t step)
{
    Loop *loop = reg_find(context, id);
    if (loop == NULL) {
        return ST_NOT_FOUND;
    }
    if (step < 0 || step >= loop->steps) {
        return ST_RANGE;
    }
    loop->notes[step] = -1;
    loop->vels[step] = 0;
    printf("OK CLEAR %s step=%" PRId64 " hits=%d\n", loop->id, step,
           dom_hits(loop));
    return ST_OK;
}

StatusCode ops_update(Context *context, const char *id, bool has_tempo,
                      int64_t tempo, bool has_steps, int64_t steps)
{
    Loop *loop = reg_find(context, id);
    if (loop == NULL) {
        return ST_NOT_FOUND;
    }
    if (!has_tempo && !has_steps) {
        return ST_BAD_ARG;
    }
    const int64_t next_tempo = has_tempo ? tempo : loop->tempo;
    const int64_t next_steps = has_steps ? steps : loop->steps;
    if (!dom_valid_tempo(next_tempo) || !dom_valid_steps(next_steps)) {
        return ST_RANGE;
    }
    dom_resize(loop, (int)next_tempo, (int)next_steps);
    printf("OK UPDATE %s tempo=%d steps=%d hits=%d\n", loop->id, loop->tempo,
           loop->steps, dom_hits(loop));
    return ST_OK;
}
