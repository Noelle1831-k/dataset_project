"use strict";

const { Species, RunRecord } = require("./store");

function computeBarrier(barrier, catalystFactor) {
  const scaled = barrier * (1000 - catalystFactor);
  return Math.floor(scaled / 1000);
}

function computeDelta(reactant, catalyst) {
  return reactant.bondEnergy - catalyst.bondEnergy;
}

function computeActivation(reactant, catalyst, tempC, pressureKPa, catalystFactor) {
  const barrierEff = computeBarrier(reactant.barrier, catalystFactor);
  const thermal = tempC * 3;
  const compression = Math.floor(pressureKPa / 50);
  return barrierEff + reactant.entropy + thermal + compression;
}

function computeYield(activation) {
  if (activation >= 90000) {
    return 0;
  }
  const pct = Math.floor((activation * 100) / 90000);
  if (pct > 100) {
    return 100;
  }
  return pct;
}

function computeRate(reactant, catalyst, activation) {
  const base = (reactant.atoms + catalyst.atoms) * 1000;
  const rate = base + activation;
  if (rate > 10000000) {
    return 10000000;
  }
  return rate;
}

function classify(deltaE) {
  if (deltaE > 0) {
    return "EXERGIC";
  }
  if (deltaE < 0) {
    return "ENDERGIC";
  }
  return "NEUTRAL";
}

function registerSpecies(store, sid, atoms, bondEnergy, entropy, barrier) {
  const previous = store.getSpecies(sid);
  const sp = new Species(sid, atoms, bondEnergy, entropy, barrier);
  store.putSpecies(sp);
  return previous;
}

function simulateRun(store, reactantId, catalystId, tempC, pressureKPa, catalystFactor) {
  const reactant = store.getSpecies(reactantId);
  const catalyst = store.getSpecies(catalystId);
  if (reactant === null || catalyst === null) {
    return "NOENT";
  }
  if (store.runCount() >= 512) {
    return "LIMIT";
  }
  const deltaE = computeDelta(reactant, catalyst);
  const activation = computeActivation(reactant, catalyst, tempC, pressureKPa, catalystFactor);
  const rate = computeRate(reactant, catalyst, activation);
  const yieldPct = computeYield(activation);
  const verdict = classify(deltaE);
  const rec = new RunRecord(store.nextRunId, reactantId, catalystId,
    deltaE, activation, rate, yieldPct, verdict);
  store.addRun(rec);
  return rec;
}

module.exports = {
  computeBarrier,
  computeDelta,
  computeActivation,
  computeYield,
  computeRate,
  classify,
  registerSpecies,
  simulateRun
};
