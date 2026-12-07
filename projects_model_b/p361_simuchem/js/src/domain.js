"use strict";

// Chemical experiment entities and the integer reaction model.

const STATUS_READY = "READY";
const STATUS_SIMULATED = "SIMULATED";

const FIELD_LIMITS = {
  atoms: { low: 1, high: 500 },
  temp: { low: 0, high: 1000 },
  pressure: { low: 1, high: 1000 },
  catalyst: { low: 0, high: 100 },
};
const MAX_CYCLES = 20;

function clamp(low, high, value) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function floorDiv(numerator, denominator) {
  return Math.floor(numerator / denominator);
}

function scaledMetrics(atoms, temp, pressure, catalyst, overrideYield) {
  let yieldBp = floorDiv(atoms * 19 + catalyst * 41 + pressure * 7 + temp * 3, 4);
  if (overrideYield === undefined) {
    yieldBp = clamp(0, 10000, yieldBp);
  } else {
    yieldBp = clamp(0, 10000, overrideYield);
  }
  const barrier = Math.max(1, atoms * 5 + 220 - catalyst * 2 - floorDiv(temp, 10));
  let stability = 10000 - Math.abs(temp - 350) * 7 - Math.abs(pressure - 500) * 3;
  stability = clamp(0, 10000, stability);
  const headroom = Math.max(0, 10000 - barrier * 20);
  const score = floorDiv(yieldBp * 6 + stability * 3 + headroom, 10);
  const energy = floorDiv(yieldBp * atoms + pressure * 13, 100);
  return { yieldBp, energy, score, stability, barrier };
}

function rebalance(reaction) {
  reaction.runs = 0;
  reaction.lastYield = 0;
  reaction.lastEnergy = 0;
  reaction.status = STATUS_READY;
  const metrics = scaledMetrics(reaction.atoms, reaction.temp,
    reaction.pressure, reaction.catalyst);
  reaction.lastYield = metrics.yieldBp;
  reaction.lastEnergy = metrics.energy;
  reaction.score = metrics.score;
  return reaction;
}

function buildReaction(ident, atoms, temp, pressure, catalyst) {
  return rebalance({
    ident, atoms, temp, pressure, catalyst,
    runs: 0, lastYield: 0, lastEnergy: 0, score: 0, status: STATUS_READY,
  });
}

function simulate(reaction, cycles) {
  const base = scaledMetrics(reaction.atoms, reaction.temp,
    reaction.pressure, reaction.catalyst);
  const runYield = clamp(0, 10000, base.yieldBp + cycles * 37);
  const energy = floorDiv(runYield * reaction.atoms + reaction.pressure * 13, 100)
    + cycles * 11;
  const headroom = Math.max(0, 10000 - base.barrier * 20);
  const score = floorDiv(runYield * 6 + base.stability * 3 + headroom, 10);
  reaction.runs += cycles;
  reaction.lastYield = runYield;
  reaction.lastEnergy = energy;
  reaction.score = score;
  reaction.status = STATUS_SIMULATED;
  return { yieldBp: runYield, energy, score };
}

module.exports = {
  STATUS_READY, STATUS_SIMULATED, FIELD_LIMITS, MAX_CYCLES,
  clamp, floorDiv, scaledMetrics, rebalance, buildReaction, simulate,
};
