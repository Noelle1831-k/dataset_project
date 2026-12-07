const store = require("./store");
const history = require("./history");

function scoreAngles(car, angles, trackGrip, difficulty) {
  let total = 0;
  let combo = 0;
  let previousDirection = 0;
  for (const angle of angles) {
    let magnitude;
    let direction;
    if (angle < 0) {
      magnitude = -angle;
      direction = -1;
    } else {
      magnitude = angle;
      direction = 1;
    }
    const base = magnitude * 120;
    const control = car.grip * 2 + Math.floor(car.power / 2);
    const weightCost = Math.floor(car.weight * magnitude / 800);
    const boost = Math.floor(trackGrip * magnitude / 1000) + difficulty * magnitude * 2;
    let corner = base + control + boost - weightCost;
    if (magnitude > car.grip) {
      corner = Math.floor(corner * 3 / 4);
    } else {
      corner += 40;
    }
    if (direction === previousDirection) {
      combo += 1;
      if (combo > 4) {
        combo = 4;
      }
    } else {
      combo = 1;
    }
    corner *= combo;
    if (magnitude >= 120) {
      corner += 300;
    } else if (magnitude >= 70) {
      corner += 150;
    } else {
      corner += 50;
    }
    total += corner;
    previousDirection = direction;
  }
  if (angles.length >= 3) {
    total += 250 * angles.length;
  }
  return total;
}

function add(session, carId, power, grip, weight) {
  if (session.cars[carId] !== undefined) {
    return "ERR DUP_CAR";
  }
  if (Object.keys(session.cars).length >= store.MAX_CARS) {
    return "ERR LIMIT";
  }
  store.putCar(session, { id: carId, power, grip, weight });
  history.record(session, { type: "ADD", id: carId });
  return "OK ADD " + carId;
}

function tune(session, carId, power, grip, weight) {
  const car = store.getCar(session, carId);
  if (car === undefined) {
    return "ERR NO_CAR";
  }
  const old = { id: carId, power: car.power, grip: car.grip, weight: car.weight };
  car.power = power;
  car.grip = grip;
  car.weight = weight;
  history.record(session, { type: "TUNE", id: carId, old });
  return "OK TUNE " + carId;
}

function deleteCar(session, carId) {
  const pair = store.removeCar(session, carId);
  if (pair[0] === null) {
    return "ERR NO_CAR";
  }
  history.record(session, { type: "DEL", id: carId, car: pair[0], runs: pair[1] });
  return "OK DEL " + carId;
}

function runDrift(session, runId, carId, angles) {
  if (store.findRun(session, runId) !== undefined) {
    return "ERR DUP_RUN";
  }
  const car = store.getCar(session, carId);
  if (car === undefined) {
    return "ERR NO_CAR";
  }
  const score = scoreAngles(car, angles, session.trackGrip, session.difficulty);
  const run = { runId, carId, score };
  if (!store.addRun(session, run)) {
    return "ERR LIMIT";
  }
  history.record(session, { type: "RUN", runId });
  return "OK RUN " + runId + " " + String(score);
}

module.exports = { scoreAngles, add, tune, deleteCar, runDrift };
