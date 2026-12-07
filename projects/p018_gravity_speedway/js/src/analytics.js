"use strict";

// Integer-only aggregate analytics and the STATS report formatter.

const { arityOk } = require("./parser");
const { leaderId } = require("./ranking");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const keys = values.slice().sort((a, b) => a - b);
  return keys[Math.floor((keys.length - 1) / 2)];
}

function meanOf(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function finishedCount(state) {
  let count = 0;
  const keys = state.ids();
  for (let i = 0; i < keys.length; i += 1) {
    if (state.vehicles.get(keys[i]).status === "FINISHED") {
      count += 1;
    }
  }
  return count;
}

function applyStats(state, args) {
  if (!arityOk(args, 0)) {
    return "ERR ARGS";
  }
  const count = state.vehicles.size;
  let sumPos = 0;
  let sumSpeed = 0;
  let sumEnergy = 0;
  const positions = [];
  const keys = state.ids();
  for (let i = 0; i < keys.length; i += 1) {
    const veh = state.vehicles.get(keys[i]);
    sumPos += veh.pos;
    sumSpeed += veh.speed;
    sumEnergy += veh.energy;
    positions.push(veh.pos);
  }
  const meanSpeed = meanOf(sumSpeed, count);
  const medianPos = lowerMedian(positions);
  return `STATS ${count} ${sumPos} ${meanSpeed} ${medianPos} ${leaderId(state)} ` +
    `${finishedCount(state)} ${sumEnergy} ${state.hazards.size} ${state.tick}`;
}

module.exports = {
  lowerMedian,
  meanOf,
  finishedCount,
  applyStats,
};
