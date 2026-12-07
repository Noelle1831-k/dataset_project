#include "app.h"

DriftResult apply_drift(Session *session, const Car *car, const Track *track,
                        long long angle, long long speed, long long ticks) {
    DriftResult result;
    result.ok = 0;
    result.err = NULL;
    result.gain = 0;
    result.combo = 0;
    result.cost = 0;
    if (angle < 15 || angle > 75) {
        result.err = "ANGLE_RANGE";
        return result;
    }
    if (speed < 40 || speed > 220) {
        result.err = "SPEED_RANGE";
        return result;
    }
    if (ticks < 1 || ticks > 20) {
        result.err = "TICKS_RANGE";
        return result;
    }
    Corner corner = corner_at(track, session->corner_index);
    long long grip_bp = session->grip_bp;
    long long power_bp = session->power_bp;
    long long weight_bp = session->weight_bp;
    long long effective_grip = car->grip * grip_bp / 10000 + track->bonus;
    long long grip_scale = 200 + effective_grip / 4;
    long long eff_power = car->power * power_bp / 10000;
    long long eff_weight = car->mass * weight_bp / 10000;
    long long style_bp = 10000 + (eff_power * 10000) / (eff_weight + 200);
    long long angle_delta = angle > corner.ideal_angle ? angle - corner.ideal_angle
                                                       : corner.ideal_angle - angle;
    long long ideal_speed = 60 + corner.tightness * 12;
    long long speed_delta = speed > ideal_speed ? speed - ideal_speed : ideal_speed - speed;
    int line_bonus = 20;
    if (angle_delta <= 4) {
        line_bonus = 250;
    } else if (angle_delta <= 10) {
        line_bonus = 120;
    }
    int combo = 0;
    if (line_bonus >= 120) {
        combo = session->combo + 1;
    }
    int capped = combo < 10 ? combo : 10;
    long long raw = angle * speed / 10;
    long long unit = raw * grip_scale / 100;
    long long zoom = unit * style_bp / 10000;
    long long per_tick = zoom * ticks;
    long long combo_bp = 10000 + capped * 250;
    long long gain = per_tick * combo_bp / 10000;
    if (speed_delta > 20) {
        gain -= (speed_delta - 20) * ticks * 3;
    }
    if (gain < 0) {
        gain = 0;
    }
    int cost = (int)(ticks * (1 + speed / 100) + eff_weight / 400);
    if (cost > session->fuel) {
        result.err = "NO_FUEL";
        return result;
    }
    Snapshot record;
    snapshot_take(session, "drift", &record);
    history_push(session, &record);
    session->score += gain;
    session->fuel -= cost;
    session->combo = combo;
    if (combo > session->max_combo) {
        session->max_combo = combo;
    }
    session->drifts += 1;
    session->corner_index = (session->corner_index + 1) % track->corner_count;
    result.ok = 1;
    result.gain = gain;
    result.combo = combo;
    result.cost = cost;
    return result;
}

SetupResult apply_setup(Session *session, long long grip_bp, long long power_bp,
                        long long weight_bp) {
    SetupResult result;
    result.ok = 0;
    result.err = NULL;
    if (!in_range(grip_bp, 5000, 15000) || !in_range(power_bp, 5000, 15000) ||
        !in_range(weight_bp, 5000, 15000)) {
        result.err = "BP_RANGE";
        return result;
    }
    Snapshot record;
    snapshot_take(session, "setup", &record);
    history_push(session, &record);
    session->grip_bp = (int)grip_bp;
    session->power_bp = (int)power_bp;
    session->weight_bp = (int)weight_bp;
    result.ok = 1;
    return result;
}

FinishResult finish_run(Session *session, Garage *garage, const Car *car, const Track *track) {
    FinishResult result;
    result.ok = 0;
    result.err = NULL;
    memset(&result.run, 0, sizeof(Run));
    if (session->drifts < 1) {
        result.err = "EMPTY_RUN";
        return result;
    }
    Run run;
    memset(&run, 0, sizeof(Run));
    run.run_id = 0;
    snprintf(run.car, sizeof(run.car), "%s", car->id);
    snprintf(run.track, sizeof(run.track), "%s", track->id);
    run.score = session->score;
    run.drifts = session->drifts;
    run.max_combo = session->max_combo;
    if (!garage_archive(garage, &run, &result.run)) {
        result.err = "RUN_LIMIT";
        return result;
    }
    result.ok = 1;
    return result;
}
