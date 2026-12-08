#include "common.h"

void dom_create(Timer *timer, const char *ident, const char *phase,
                int64_t turns, int64_t budget, int64_t alert)
{
    memset(timer, 0, sizeof(*timer));
    snprintf(timer->ident, sizeof(timer->ident), "%s", ident);
    snprintf(timer->phase, sizeof(timer->phase), "%s", phase);
    timer->turns = turns;
    timer->budget = budget;
    timer->alert = alert;
    timer->used = 0;
    timer->elapsed = 0;
    timer->alerts = 0;
    timer->flagged = false;
    timer->state = TS_ACTIVE;
    timer->total_turns = turns;
}

int64_t dom_remaining(const Timer *timer)
{
    int64_t left = timer->budget - timer->used;
    return left > 0 ? left : 0;
}

const char *dom_state_name(TimerState state)
{
    switch (state) {
    case TS_ACTIVE:
        return "ACTIVE";
    case TS_PAUSED:
        return "PAUSED";
    case TS_FINISHED:
        return "FINISHED";
    }
    return "ACTIVE";
}

bool dom_hold(Timer *timer)
{
    if (timer->state != TS_ACTIVE) {
        return false;
    }
    timer->state = TS_PAUSED;
    return true;
}

bool dom_resume(Timer *timer)
{
    if (timer->state != TS_PAUSED) {
        return false;
    }
    timer->state = TS_ACTIVE;
    return true;
}

bool dom_end_turn(Timer *timer)
{
    if (timer->state == TS_FINISHED || timer->turns <= 0) {
        return false;
    }
    timer->turns -= 1;
    timer->used = 0;
    timer->flagged = false;
    if (timer->turns == 0) {
        timer->state = TS_FINISHED;
    }
    return true;
}

bool dom_consume(Timer *timer, int64_t seconds, int64_t *ended, bool *alerted)
{
    if (timer->state != TS_ACTIVE) {
        return false;
    }
    timer->used += seconds;
    timer->elapsed += seconds;
    *ended = 0;
    while (timer->used >= timer->budget && timer->turns > 0) {
        timer->used -= timer->budget;
        timer->turns -= 1;
        timer->flagged = false;
        *ended += 1;
        if (timer->turns == 0) {
            timer->state = TS_FINISHED;
            timer->used = 0;
            break;
        }
    }
    *alerted = false;
    if (timer->state == TS_ACTIVE && !timer->flagged &&
        dom_remaining(timer) <= timer->alert) {
        timer->flagged = true;
        timer->alerts += 1;
        *alerted = true;
    }
    return true;
}
