"use strict";

const { STATUS_RUNNING, STATUS_FINISHED } = require("./store");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function compareFinished(left, right) {
  if (left.ticks !== right.ticks) {
    return left.ticks - right.ticks;
  }
  return compareIds(left.id, right.id);
}

function comparePosition(left, right) {
  if (left.pos !== right.pos) {
    return right.pos - left.pos;
  }
  return compareIds(left.id, right.id);
}

function classify(car) {
  if (car.status === STATUS_FINISHED) {
    return 0;
  }
  if (car.status === STATUS_RUNNING) {
    return 1;
  }
  return 2;
}

function orderCars(cars) {
  const finished = [];
  const running = [];
  const crashed = [];
  for (const car of cars) {
    const group = classify(car);
    if (group === 0) {
      finished.push(car);
    } else if (group === 1) {
      running.push(car);
    } else if (group === 2) {
      crashed.push(car);
    }
  }
  finished.sort(compareFinished);
  running.sort(comparePosition);
  crashed.sort(comparePosition);
  return finished.concat(running, crashed);
}

function rankRows(cars) {
  const rows = [];
  let rank = 1;
  for (const car of orderCars(cars)) {
    rows.push([rank, car]);
    rank += 1;
  }
  return rows;
}

function leader(cars) {
  const ordered = orderCars(cars);
  if (ordered.length === 0) {
    return null;
  }
  return ordered[0];
}

module.exports = {
  compareIds,
  compareFinished,
  comparePosition,
  classify,
  orderCars,
  rankRows,
  leader,
};
