"use strict";

function comesFirst(left, right) {
  if (left.best !== right.best) {
    return left.best > right.best;
  }
  return left.id < right.id;
}

function rankedCars(store) {
  const result = [];
  for (const car of store.orderedCars()) {
    let pos = result.length;
    while (pos > 0 && comesFirst(car, result[pos - 1])) {
      pos -= 1;
    }
    result.splice(pos, 0, car);
  }
  return result;
}

function topLines(store, limit = 3) {
  const lines = [];
  const ranked = rankedCars(store);
  for (let index = 0; index < ranked.length; index += 1) {
    if (index >= limit) {
      break;
    }
    const car = ranked[index];
    lines.push(`TOP rank=${index + 1} id=${car.id} best=${car.best} runs=${car.runs}`);
  }
  return lines;
}

module.exports = { comesFirst, rankedCars, topLines };
