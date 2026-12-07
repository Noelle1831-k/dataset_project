const { Car } = require("./store");
const MAX_HISTORY = 1024;

function snapshotCars(state) {
  const copies = [];
  for (const car of state.cars) {
    const copy = new Car(car.cid, car.speed, car.eff, state.fuelCap);
    copy.pos = car.pos;
    copy.fuel = car.fuel;
    copy.elapsed = car.elapsed;
    copy.points = car.points;
    copy.finished = car.finished;
    copies.push(copy);
  }
  return copies;
}

function record(state, label) {
  if (state.history.length >= MAX_HISTORY) {
    return false;
  }
  state.history.push({ label, cars: snapshotCars(state), retired: state.retired });
  return true;
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const entry = state.history.pop();
  state.cars = entry.cars;
  state.retired = entry.retired;
  return entry.label;
}

module.exports = { MAX_HISTORY, record, undo };
