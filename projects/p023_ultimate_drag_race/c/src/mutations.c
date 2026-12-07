#include "app.h"

void do_init(App *app, const Tokens *args, Output *out) {
    if (args->count != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int track_len = 0;
    if (!parse_range(args->items[0], 10, 100000, &track_len)) {
        out_add(out, "ERR ARG");
        return;
    }
    Engine *eng = &app->engine;
    eng->track_len = track_len;
    eng->car_count = 0;
    memset(&eng->race, 0, sizeof(Race));
    eng->has_race = 0;
    eng->races_done = 0;
    out_add(out, "OK INIT %d", track_len);
}

void do_car(App *app, const Tokens *args, Output *out) {
    if (args->count != 4) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!is_valid_id(args->items[0])) {
        out_add(out, "ERR ARG");
        return;
    }
    int accel = 0;
    int top_speed = 0;
    int nitro = 0;
    if (!parse_range(args->items[1], 1, 300, &accel) ||
        !parse_range(args->items[2], 1, 2000, &top_speed) ||
        !parse_range(args->items[3], 0, MAX_NITRO, &nitro)) {
        out_add(out, "ERR ARG");
        return;
    }
    Engine *eng = &app->engine;
    if (eng->track_len <= 0) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (accel > top_speed) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    if (find_car(eng, args->items[0]) >= 0) {
        out_add(out, "ERR DUP_CAR");
        return;
    }
    if (eng->car_count >= MAX_CARS) {
        out_add(out, "ERR FULL");
        return;
    }
    car_init(&eng->cars[eng->car_count], args->items[0], accel, top_speed, nitro);
    eng->car_count += 1;
    out_add(out, "OK CAR %s %d %d %d", args->items[0], accel, top_speed, nitro);
}

void do_race(App *app, const Tokens *args, Output *out) {
    if (args->count != 2) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!is_valid_id(args->items[0]) || !is_valid_id(args->items[1])) {
        out_add(out, "ERR ARG");
        return;
    }
    Engine *eng = &app->engine;
    if (eng->track_len <= 0) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (strcmp(args->items[0], args->items[1]) == 0) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    if (eng->has_race && eng->race.active) {
        out_add(out, "ERR RACE_ACTIVE");
        return;
    }
    int ia = find_car(eng, args->items[0]);
    int ib = find_car(eng, args->items[1]);
    if (ia < 0 || ib < 0) {
        out_add(out, "ERR NO_CAR");
        return;
    }
    race_init(&eng->race, ia, ib, args->items[0], args->items[1]);
    eng->has_race = 1;
    out_add(out, "OK RACE %s %s", args->items[0], args->items[1]);
}

void do_nitro(App *app, const Tokens *args, Output *out) {
    if (args->count != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!is_valid_id(args->items[0])) {
        out_add(out, "ERR ARG");
        return;
    }
    Engine *eng = &app->engine;
    if (!eng->has_race || !eng->race.active) {
        out_add(out, "ERR NO_RACE");
        return;
    }
    int index = find_car(eng, args->items[0]);
    if (index < 0) {
        out_add(out, "ERR NO_CAR");
        return;
    }
    if (index != eng->race.ia && index != eng->race.ib) {
        out_add(out, "ERR NOT_RACING");
        return;
    }
    Car *car = get_car(eng, args->items[0]);
    if (car->nitro <= 0) {
        out_add(out, "ERR NO_NITRO");
        return;
    }
    int is_lane_a = index == eng->race.ia;
    if (is_lane_a && eng->race.boost_a > 0) {
        out_add(out, "ERR NITRO_ACTIVE");
        return;
    }
    if (!is_lane_a && eng->race.boost_b > 0) {
        out_add(out, "ERR NITRO_ACTIVE");
        return;
    }
    if (is_lane_a) {
        eng->race.boost_a = BOOST_TICKS;
    } else {
        eng->race.boost_b = BOOST_TICKS;
    }
    car->nitro -= 1;
    out_add(out, "OK NITRO %s %d", args->items[0], car->nitro);
}

void apply_tick(App *app, Race *race) {
    Car *car_a = &app->engine.cars[race->ia];
    int accel_a = car_a->accel;
    if (race->boost_a > 0) {
        accel_a = accel_a * 2;
        race->boost_a -= 1;
    }
    int speed_a = race->spd_a + accel_a;
    if (speed_a > car_a->top_speed) {
        speed_a = car_a->top_speed;
    }
    race->spd_a = speed_a;
    race->pos_a += speed_a;
    Car *car_b = &app->engine.cars[race->ib];
    int accel_b = car_b->accel;
    if (race->boost_b > 0) {
        accel_b = accel_b * 2;
        race->boost_b -= 1;
    }
    int speed_b = race->spd_b + accel_b;
    if (speed_b > car_b->top_speed) {
        speed_b = car_b->top_speed;
    }
    race->spd_b = speed_b;
    race->pos_b += speed_b;
    race->ticks += 1;
}

int resolve_finish(App *app, Race *race) {
    Engine *eng = &app->engine;
    int crossed_a = race->pos_a >= eng->track_len;
    int crossed_b = race->pos_b >= eng->track_len;
    if (!crossed_a && !crossed_b) {
        return 0;
    }
    int winner_lane = 0;
    if (crossed_a && crossed_b) {
        if (race->pos_b > race->pos_a) {
            winner_lane = 1;
        } else if (race->pos_a == race->pos_b && strcmp(race->b, race->a) < 0) {
            winner_lane = 1;
        }
    } else if (crossed_b) {
        winner_lane = 1;
    }
    race->active = 0;
    race->time = race->ticks;
    if (winner_lane == 0) {
        strcpy(race->winner, race->a);
    } else {
        strcpy(race->winner, race->b);
    }
    eng->cars[race->ia].races += 1;
    eng->cars[race->ib].races += 1;
    Car *winner_car = winner_lane == 0 ? &eng->cars[race->ia] : &eng->cars[race->ib];
    winner_car->wins += 1;
    if (winner_car->best == 0 || race->time < winner_car->best) {
        winner_car->best = race->time;
    }
    if (winner_car->nitro < MAX_NITRO) {
        winner_car->nitro += 1;
    }
    eng->races_done += 1;
    return 1;
}

void do_step(App *app, const Tokens *args, Output *out) {
    if (args->count != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int ticks = 0;
    if (!parse_range(args->items[0], 1, 5000, &ticks)) {
        out_add(out, "ERR ARG");
        return;
    }
    Engine *eng = &app->engine;
    if (!eng->has_race || !eng->race.active) {
        out_add(out, "ERR NO_RACE");
        return;
    }
    int applied = 0;
    int finished = 0;
    while (applied < ticks) {
        if (!eng->race.active) {
            break;
        }
        apply_tick(app, &eng->race);
        applied += 1;
        finished = resolve_finish(app, &eng->race);
    }
    out_add(out, "OK STEP %d", applied);
    if (finished) {
        out_add(out, "FINISH %s %d", eng->race.winner, eng->race.time);
    }
}
