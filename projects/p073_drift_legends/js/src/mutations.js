"use strict";

const store = require("./store");

function idiv(left, right) {
  return Math.floor(left / right);
}

function evaluateDrift(car, track, corner, session, angle, speed, ticks) {
  const gripBp = session.gripBp;
  const powerBp = session.powerBp;
  const weightBp = session.weightBp;
  const effectiveGrip = idiv(car.grip * gripBp, 10000) + track.bonus;
  const gripScale = 200 + idiv(effectiveGrip, 4);
  const effPower = idiv(car.power * powerBp, 10000);
  const effWeight = idiv(car.mass * weightBp, 10000);
  const styleBp = 10000 + idiv(effPower * 10000, effWeight + 200);
  const angleDelta = Math.abs(angle - corner[0]);
  const idealSpeed = 60 + corner[1] * 12;
  const speedDelta = Math.abs(speed - idealSpeed);
  let lineBonus = 20;
  if (angleDelta <= 4) {
    lineBonus = 250;
  } else if (angleDelta <= 10) {
    lineBonus = 120;
  }
  let combo = 0;
  if (lineBonus >= 120) {
    combo = session.combo + 1;
  }
  const capped = combo < 10 ? combo : 10;
  const raw = idiv(angle * speed, 10);
  const unit = idiv(raw * gripScale, 100);
  const zoom = idiv(unit * styleBp, 10000);
  const perTick = zoom * ticks;
  const comboBp = 10000 + capped * 250;
  let gain = idiv(perTick * comboBp, 10000);
  if (speedDelta > 20) {
    gain -= (speedDelta - 20) * ticks * 3;
  }
  if (gain < 0) {
    gain = 0;
  }
  const cost = ticks * (1 + idiv(speed, 100)) + idiv(effWeight, 400);
  return [gain, combo, cost];
}

function applyDrift(session, car, track, angle, speed, ticks) {
  if (angle < 15 || angle > 75) {
    return { err: "ANGLE_RANGE", info: null };
  }
  if (speed < 40 || speed > 220) {
    return { err: "SPEED_RANGE", info: null };
  }
  if (ticks < 1 || ticks > 20) {
    return { err: "TICKS_RANGE", info: null };
  }
  const corner = store.cornerOf(track, session.cornerIndex);
  const [gain, combo, cost] = evaluateDrift(car, track, corner, session, angle, speed, ticks);
  if (cost > session.fuel) {
    return { err: "NO_FUEL", info: null };
  }
  store.pushHistory(session, store.snapshot(session, "drift"));
  session.score += gain;
  session.fuel -= cost;
  session.combo = combo;
  if (combo > session.maxCombo) {
    session.maxCombo = combo;
  }
  session.drifts += 1;
  session.cornerIndex = (session.cornerIndex + 1) % track.corners.length;
  return { err: null, info: { gain: gain, combo: combo, cost: cost } };
}

function applySetup(session, gripBp, powerBp, weightBp) {
  for (const value of [gripBp, powerBp, weightBp]) {
    if (value < 5000 || value > 15000) {
      return { err: "BP_RANGE", info: null };
    }
  }
  store.pushHistory(session, store.snapshot(session, "setup"));
  session.gripBp = gripBp;
  session.powerBp = powerBp;
  session.weightBp = weightBp;
  return { err: null, info: { grip: gripBp, power: powerBp, weight: weightBp } };
}

function finishRun(session, garage, car, track) {
  if (session.drifts < 1) {
    return { err: "EMPTY_RUN", info: null };
  }
  const run = {
    car: car.id,
    track: track.id,
    score: session.score,
    drifts: session.drifts,
    maxCombo: session.maxCombo,
  };
  const entry = garage.archive(run);
  if (entry === null) {
    return { err: "RUN_LIMIT", info: null };
  }
  return { err: null, info: entry };
}

module.exports = { evaluateDrift, applyDrift, applySetup, finishRun };
