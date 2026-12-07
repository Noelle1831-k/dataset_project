#include "app.hpp"

DriftResult applyDrift(Session &session, const Car &car, const Track &track,
                       long long angle, long long speed, long long ticks) {
    DriftResult result;
    result.ok = false;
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
    Corner corner = cornerAt(track, session.cornerIndex);
    long long gripBp = session.gripBp;
    long long powerBp = session.powerBp;
    long long weightBp = session.weightBp;
    long long effectiveGrip = car.grip * gripBp / 10000 + track.bonus;
    long long gripScale = 200 + effectiveGrip / 4;
    long long effPower = car.power * powerBp / 10000;
    long long effWeight = car.mass * weightBp / 10000;
    long long styleBp = 10000 + (effPower * 10000) / (effWeight + 200);
    long long angleDelta = angle > corner.idealAngle ? angle - corner.idealAngle
                                                     : corner.idealAngle - angle;
    long long idealSpeed = 60 + corner.tightness * 12;
    long long speedDelta = speed > idealSpeed ? speed - idealSpeed : idealSpeed - speed;
    int lineBonus = 20;
    if (angleDelta <= 4) {
        lineBonus = 250;
    } else if (angleDelta <= 10) {
        lineBonus = 120;
    }
    int combo = 0;
    if (lineBonus >= 120) {
        combo = session.combo + 1;
    }
    int capped = combo < 10 ? combo : 10;
    long long raw = angle * speed / 10;
    long long unit = raw * gripScale / 100;
    long long zoom = unit * styleBp / 10000;
    long long perTick = zoom * ticks;
    long long comboBp = 10000 + capped * 250;
    long long gain = perTick * comboBp / 10000;
    if (speedDelta > 20) {
        gain -= (speedDelta - 20) * ticks * 3;
    }
    if (gain < 0) {
        gain = 0;
    }
    int cost = static_cast<int>(ticks * (1 + speed / 100) + effWeight / 400);
    if (cost > session.fuel) {
        result.err = "NO_FUEL";
        return result;
    }
    pushHistory(session, snapshot(session, "drift"));
    session.score += gain;
    session.fuel -= cost;
    session.combo = combo;
    if (combo > session.maxCombo) {
        session.maxCombo = combo;
    }
    session.drifts += 1;
    session.cornerIndex = (session.cornerIndex + 1) % static_cast<int>(track.corners.size());
    result.ok = true;
    result.gain = gain;
    result.combo = combo;
    result.cost = cost;
    return result;
}

SetupResult applySetup(Session &session, long long gripBp, long long powerBp, long long weightBp) {
    SetupResult result;
    result.ok = false;
    if (!inRange(gripBp, 5000, 15000) || !inRange(powerBp, 5000, 15000) ||
        !inRange(weightBp, 5000, 15000)) {
        result.err = "BP_RANGE";
        return result;
    }
    pushHistory(session, snapshot(session, "setup"));
    session.gripBp = static_cast<int>(gripBp);
    session.powerBp = static_cast<int>(powerBp);
    session.weightBp = static_cast<int>(weightBp);
    result.ok = true;
    return result;
}

FinishResult finishRun(Session &session, Garage &garage, const Car &car, const Track &track) {
    FinishResult result;
    result.ok = false;
    if (session.drifts < 1) {
        result.err = "EMPTY_RUN";
        return result;
    }
    Run run;
    run.runId = 0;
    run.car = car.id;
    run.track = track.id;
    run.score = session.score;
    run.drifts = session.drifts;
    run.maxCombo = session.maxCombo;
    if (!archiveRun(garage, run, result.run)) {
        result.err = "RUN_LIMIT";
        return result;
    }
    result.ok = true;
    return result;
}
