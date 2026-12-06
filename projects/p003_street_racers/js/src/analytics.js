"use strict";

const parser = require("./parser");

function score_of(car) {
  let value = car.pos * 100 + car.speed * 7 + car.handling * 5;
  value += car.nitro * 30 - car.heat * 3 - car.fuel;
  if (car.busted) {
    value -= 500;
  }
  return value;
}

function median_of(values) {
  if (values.length === 0) {
    return 0;
  }
  const data = values.slice().sort((a, b) => a - b);
  const n = data.length;
  if (n % 2 === 1) {
    return data[Math.floor(n / 2)];
  }
  const lower = data[n / 2 - 1];
  const upper = data[n / 2];
  return Math.floor((lower + upper) / 2);
}

function aggregate(race) {
  let total = 0;
  let active = 0;
  let finished = 0;
  let busted = 0;
  let top = 0;
  const positions = [];
  for (const car of race.cars) {
    total += car.pos;
    positions.push(car.pos);
    if (car.pos > top) {
      top = car.pos;
    }
    if (car.busted) {
      busted += 1;
    } else if (car.finished) {
      finished += 1;
    } else {
      active += 1;
    }
  }
  const count = race.cars.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = median_of(positions);
  return {
    cars: count,
    active,
    finished,
    busted,
    total_pos: total,
    mean,
    median,
    top,
  };
}

function handle_stats(race, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  if (parts.length !== 1) {
    return { lines: [], err: "ERR ARG" };
  }
  const data = aggregate(race);
  let line = `STATS cars=${data.cars} active=${data.active} ` +
    `finished=${data.finished} busted=${data.busted} total_pos=${data.total_pos} `;
  line += `mean_pos=${data.mean} median_pos=${data.median} top_pos=${data.top} ` +
    `nitro_used=${race.nitro_used} actions=${race.actions}`;
  return { lines: [line], err: null };
}

function handle_eval(race, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  if (parts.length !== 2) {
    return { lines: [], err: "ERR ARG" };
  }
  const cid = parser.parse_int(parts[1], 1, 100000);
  if (cid === null) {
    return { lines: [], err: "ERR ARG" };
  }
  const car = race.find(cid);
  if (car === null) {
    return { lines: [], err: "ERR NOTFOUND" };
  }
  return { lines: [`EVAL ${cid} ${score_of(car)}`], err: null };
}

module.exports = { score_of, median_of, aggregate, handle_stats, handle_eval };
