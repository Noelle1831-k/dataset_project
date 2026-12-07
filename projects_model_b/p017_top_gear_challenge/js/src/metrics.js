"use strict";

const { STATUS_FINISHED } = require("./domain");

function scoreOf(car, session) {
  let total = Math.floor(car.dist / 5);
  total += car.bonus * 20;
  if (car.status === STATUS_FINISHED) {
    total += (session.limit - car.ticks) * 2;
  }
  total -= car.wear * 3;
  return total;
}

function medianInt(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentileInt(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  if (percent <= 0) {
    return ordered[0];
  }
  if (percent >= 100) {
    return ordered[ordered.length - 1];
  }
  return ordered[Math.floor(((ordered.length - 1) * percent) / 100)];
}

function carLine(car) {
  return "CAR id=" + car.cid + " name=" + car.name +
    " dist=" + String(car.dist) + " ticks=" + String(car.ticks) +
    " fuel=" + String(car.fuel) + " wear=" + String(car.wear) +
    " bonus=" + String(car.bonus) + " moves=" + String(car.moves) +
    " status=" + car.status;
}

function rowLine(position, car, score) {
  return "ROW pos=" + String(position) + " id=" + car.cid +
    " score=" + String(score) + " dist=" + String(car.dist) +
    " ticks=" + String(car.ticks) + " status=" + car.status;
}

function snapshotLines(registry) {
  const session = registry.getSession();
  const cars = registry.sortedCars();
  const tickValues = cars.map((car) => car.ticks);
  const header = "STATE track=" + session.track +
    " laps=" + String(session.laps) + " limit=" + String(session.limit) +
    " cars=" + String(registry.count()) +
    " moves=" + String(session.moves) +
    " undo=" + String(session.undos) +
    " finished=" + String(registry.countStatus(STATUS_FINISHED)) +
    " median_ticks=" + String(medianInt(tickValues)) +
    " p90_ticks=" + String(percentileInt(tickValues, 90));
  const lines = [header];
  for (const car of cars) {
    lines.push(carLine(car));
  }
  return lines;
}

module.exports = { scoreOf, medianInt, percentileInt, carLine, rowLine, snapshotLines };
