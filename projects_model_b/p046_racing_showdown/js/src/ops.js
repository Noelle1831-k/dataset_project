"use strict";

const {
  ACTIVE, FINISHED, finishBonus, modeEnergyCost, obstacleLoss, tickDelta,
} = require("./domain");

function applyStrategy(car, mode, aggression) {
  if (car.status !== ACTIVE) {
    return "STATE";
  }
  car.mode = mode;
  car.aggression = aggression;
  return null;
}

function compareFinishers(left, right) {
  if (left.dist !== right.dist) {
    return right.dist - left.dist;
  }
  if (left.cid < right.cid) {
    return -1;
  }
  if (left.cid > right.cid) {
    return 1;
  }
  return 0;
}

function updateCar(state, car, index, tick, events) {
  const cost = modeEnergyCost(car.mode);
  let stall = false;
  if (car.energy < cost) {
    car.energy = 0;
    stall = true;
  } else {
    car.energy -= cost;
  }
  let delta = tickDelta(car, state.config);
  if (stall) {
    delta = Math.floor(delta / 2);
    events.push(`EVENT id=${car.cid} kind=STALL`);
  }
  if ((tick + index) % 6 === 0) {
    const loss = obstacleLoss(car);
    const applied = delta > loss ? loss : delta - 1;
    delta = delta > loss ? delta - loss : 1;
    events.push(`EVENT id=${car.cid} kind=OBSTACLE loss=${applied}`);
  }
  if (car.mode === "ATTACK" && car.aggression >= 50 && car.boost >= 20 && tick % 4 === 0) {
    const gain = 5 + Math.floor(car.boost / 10);
    delta += gain;
    events.push(`EVENT id=${car.cid} kind=BOOST gain=${gain}`);
  }
  car.dist += delta;
  car.score += Math.floor(delta / 2);
  const newLap = Math.min(state.config.laps, Math.floor(car.dist / state.config.track));
  if (newLap > car.lap) {
    const lapGain = 100 * (newLap - car.lap);
    car.score += lapGain;
    car.energy = Math.min(100, car.energy + 15);
    events.push(`EVENT id=${car.cid} kind=LAP lap=${newLap} gain=${lapGain}`);
  }
  car.lap = newLap;
  return car.dist >= state.config.track * state.config.laps;
}

function runSteps(state, count, emit) {
  const total = state.config.track * state.config.laps;
  for (let step = 0; step < count; step += 1) {
    state.tick += 1;
    const tick = state.tick;
    const events = [];
    const updated = [];
    const finishers = [];
    for (let index = 0; index < state.cars.length; index += 1) {
      const car = state.cars[index];
      if (car.status !== ACTIVE) {
        continue;
      }
      const reached = updateCar(state, car, index, tick, events);
      updated.push(car);
      if (reached) {
        finishers.push(car);
      }
    }
    finishers.sort(compareFinishers);
    const finishEvents = [];
    for (const car of finishers) {
      car.status = FINISHED;
      state.finishOrder.push(car.cid);
      car.finishPos = state.finishOrder.length;
      const bonus = finishBonus(car.finishPos);
      car.score += bonus;
      finishEvents.push(`EVENT id=${car.cid} kind=FINISH pos=${car.finishPos} bonus=${bonus}`);
    }
    emit(`TICK t=${tick}`);
    for (const line of events) {
      emit(line);
    }
    for (const line of finishEvents) {
      emit(line);
    }
    for (const car of updated) {
      const pos = car.status === FINISHED ? ` pos=${car.finishPos}` : "";
      emit(
        `CAR id=${car.cid} dist=${car.dist} lap=${car.lap} energy=${car.energy} ` +
        `score=${car.score} status=${car.status}${pos}`
      );
    }
    let active = 0;
    for (const car of state.cars) {
      if (car.status === ACTIVE) {
        active += 1;
      }
    }
    emit(`END t=${tick} active=${active} finished=${state.finishOrder.length} total=${total}`);
  }
}

module.exports = { applyStrategy, runSteps, updateCar };
