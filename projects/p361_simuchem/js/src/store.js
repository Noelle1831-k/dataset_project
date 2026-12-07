"use strict";

const { MAX_SPECIES, MAX_RUNS } = require("./parser");

class Species {
  constructor(sid, atoms, bondEnergy, entropy, barrier) {
    this.sid = sid;
    this.atoms = atoms;
    this.bondEnergy = bondEnergy;
    this.entropy = entropy;
    this.barrier = barrier;
  }
}

class RunRecord {
  constructor(runId, reactant, catalyst, deltaE, activation, rate, yieldPct, verdict) {
    this.runId = runId;
    this.reactant = reactant;
    this.catalyst = catalyst;
    this.deltaE = deltaE;
    this.activation = activation;
    this.rate = rate;
    this.yieldPct = yieldPct;
    this.verdict = verdict;
  }
}

class Store {
  constructor() {
    this.species = new Map();
    this.runs = [];
    this.nextRunId = 1;
  }

  reset() {
    this.species = new Map();
    this.runs = [];
    this.nextRunId = 1;
  }

  speciesCount() {
    return this.species.size;
  }

  hasSpecies(sid) {
    return this.species.has(sid);
  }

  getSpecies(sid) {
    const found = this.species.get(sid);
    if (found === undefined) {
      return null;
    }
    return found;
  }

  canAddSpecies(sid) {
    if (this.species.has(sid)) {
      return true;
    }
    return this.species.size < MAX_SPECIES;
  }

  putSpecies(sp) {
    const existed = this.species.has(sp.sid);
    this.species.set(sp.sid, sp);
    return existed;
  }

  removeSpecies(sid) {
    if (!this.species.has(sid)) {
      return false;
    }
    this.species.delete(sid);
    return true;
  }

  addRun(rec) {
    if (this.runs.length >= MAX_RUNS) {
      return false;
    }
    this.runs.push(rec);
    if (rec.runId >= this.nextRunId) {
      this.nextRunId = rec.runId + 1;
    }
    return true;
  }

  runCount() {
    return this.runs.length;
  }

  findRun(runId) {
    for (const rec of this.runs) {
      if (rec.runId === runId) {
        return rec;
      }
    }
    return null;
  }

  popRun() {
    if (this.runs.length === 0) {
      return null;
    }
    return this.runs.pop();
  }
}

module.exports = { Species, RunRecord, Store, MAX_SPECIES, MAX_RUNS };
