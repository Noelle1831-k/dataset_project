"use strict";

const { needArgs } = require("./parser");
const { leader } = require("./ranking");
const { STATUS_RUNNING, STATUS_FINISHED, STATUS_CRASHED } = require("./store");

function countStatus(cars, status) {
  let total = 0;
  for (const car of cars) {
    if (car.status === status) {
      total += 1;
    }
  }
  return total;
}

function sumPositions(cars) {
  let total = 0;
  for (const car of cars) {
    total += car.pos;
  }
  return total;
}

function fastestFinish(cars) {
  let best = null;
  for (const car of cars) {
    if (car.status !== STATUS_FINISHED) {
      continue;
    }
    if (best === null || car.ticks < best) {
      best = car.ticks;
    }
  }
  return best;
}

function cmdStats(world, args) {
  needArgs(args, 0);
  const race = world.require();
  const cars = race.allCars();
  const total = cars.length;
  const running = countStatus(cars, STATUS_RUNNING);
  const finished = countStatus(cars, STATUS_FINISHED);
  const crashed = countStatus(cars, STATUS_CRASHED);
  const posSum = sumPositions(cars);
  const top = leader(cars);
  const lead = top === null ? "-" : top.id;
  const avg = total > 0 ? Math.trunc(posSum / total) : 0;
  const best = fastestFinish(cars);
  const bestText = best === null ? "-" : String(best);
  const parts = [
    "STATS",
    "cars=" + String(total),
    "running=" + String(running),
    "finished=" + String(finished),
    "crashed=" + String(crashed),
    "total_pos=" + String(posSum),
    "lead=" + lead,
    "avg_pos=" + String(avg),
    "best_ticks=" + bestText,
  ];
  return parts.join(" ");
}

module.exports = { countStatus, sumPositions, fastestFinish, cmdStats };
