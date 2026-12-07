#include "app.h"

void format_lane(const App *app, const Race *race, int lane, char *buf) {
    const Car *car = lane == 0 ? &app->engine.cars[race->ia] : &app->engine.cars[race->ib];
    int pos = lane == 0 ? race->pos_a : race->pos_b;
    int speed = lane == 0 ? race->spd_a : race->spd_b;
    int boost = lane == 0 ? race->boost_a : race->boost_b;
    snprintf(buf, MAX_LINE_LEN, "LANE %s %d %d %d %d", car->id, pos, speed, boost, car->nitro);
}

void do_state(App *app, const Tokens *args, Output *out) {
    if (args->count != 0) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    Engine *eng = &app->engine;
    if (eng->track_len <= 0 && !eng->has_race) {
        out_add(out, "STATE IDLE 0");
        return;
    }
    if (!eng->has_race) {
        out_add(out, "STATE IDLE %d", eng->track_len);
        return;
    }
    Race *race = &eng->race;
    if (race->active) {
        out_add(out, "STATE ACTIVE %d %d", eng->track_len, race->ticks);
    } else {
        out_add(out, "STATE DONE %d %s %d", eng->track_len, race->winner, race->time);
    }
    char buf[MAX_LINE_LEN];
    for (int lane = 0; lane < 2; lane += 1) {
        format_lane(app, race, lane, buf);
        out_add(out, "%s", buf);
    }
}
