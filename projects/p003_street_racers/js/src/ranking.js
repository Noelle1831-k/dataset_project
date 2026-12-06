"use strict";

function sort_key(car) {
  if (car.busted) {
    return [2, car.cid, 0, 0];
  }
  if (car.finished) {
    return [0, car.order, 0, 0];
  }
  return [1, -car.pos, car.heat, car.cid];
}

function compare_cars(a, b) {
  const left = sort_key(a);
  const right = sort_key(b);
  for (let i = 0; i < left.length; i += 1) {
    if (left[i] < right[i]) {
      return -1;
    }
    if (left[i] > right[i]) {
      return 1;
    }
  }
  return 0;
}

function ordered(race, limit) {
  const roster = race.cars.slice().sort(compare_cars);
  if (limit !== null && limit < roster.length) {
    return roster.slice(0, limit);
  }
  return roster;
}

function handle_rank(race, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  let limit = null;
  if (parts.length === 2) {
    const text = parts[1];
    if (!text || text.length > 2) {
      return { lines: [], err: "ERR ARG" };
    }
    for (let i = 0; i < text.length; i += 1) {
      const ch = text[i];
      if (ch < "0" || ch > "9") {
        return { lines: [], err: "ERR ARG" };
      }
    }
    limit = Number(text);
    if (limit < 1 || limit > 32) {
      return { lines: [], err: "ERR ARG" };
    }
  } else if (parts.length !== 1) {
    return { lines: [], err: "ERR ARG" };
  }
  const roster = ordered(race, limit);
  const lines = [`RANK ${roster.length}`];
  let rank = 1;
  for (const car of roster) {
    const line = `CAR ${rank} ${car.cid} ${car.name} ${car.pos} ${car.heat} ` +
      `${car.fuel} ${car.status()}`;
    lines.push(line);
    rank += 1;
  }
  return { lines, err: null };
}

module.exports = { sort_key, compare_cars, ordered, handle_rank };
