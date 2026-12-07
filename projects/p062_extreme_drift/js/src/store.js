const MAX_CARS = 64;
const MAX_RUNS = 512;

function newSession(trackGrip, difficulty) {
  return {
    trackGrip,
    difficulty,
    initialized: true,
    cars: {},
    runs: [],
    history: [],
  };
}

function getCar(session, carId) {
  return session.cars[carId];
}

function putCar(session, car) {
  session.cars[car.id] = {
    id: car.id,
    power: car.power,
    grip: car.grip,
    weight: car.weight,
  };
}

function removeCar(session, carId) {
  const car = session.cars[carId];
  if (car === undefined) {
    return [null, []];
  }
  delete session.cars[carId];
  const removed = [];
  const kept = [];
  for (const run of session.runs) {
    if (run.carId === carId) {
      removed.push(run);
    } else {
      kept.push(run);
    }
  }
  session.runs = kept;
  return [car, removed];
}

function restoreCar(session, car, runs) {
  putCar(session, car);
  for (const run of runs) {
    session.runs.push(run);
  }
}

function findRun(session, runId) {
  for (const run of session.runs) {
    if (run.runId === runId) {
      return run;
    }
  }
  return undefined;
}

function addRun(session, run) {
  if (session.runs.length >= MAX_RUNS) {
    return false;
  }
  session.runs.push(run);
  return true;
}

function removeRun(session, runId) {
  for (let index = 0; index < session.runs.length; index += 1) {
    if (session.runs[index].runId === runId) {
      const removed = session.runs[index];
      session.runs.splice(index, 1);
      return removed;
    }
  }
  return undefined;
}

module.exports = {
  MAX_CARS, MAX_RUNS, newSession, getCar, putCar,
  removeCar, restoreCar, findRun, addRun, removeRun,
};
