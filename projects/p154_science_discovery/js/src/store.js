"use strict";

const MAX_EXP = 256;
const MAX_TRIALS = 4096;
const MAX_HISTORY = 8192;
const STATE_NAMES = ["OPEN", "LOCKED", "ARCHIVED"];

class Experiment {
  constructor(eid, field, budget, difficulty) {
    this.eid = eid;
    this.field = field;
    this.budget = budget;
    this.difficulty = difficulty;
    this.spent = 0;
    this.trialCount = 0;
    this.yieldSum = 0;
    this.state = 0;
    this.alive = true;
  }

  stateName() {
    return STATE_NAMES[this.state];
  }
}

class Trial {
  constructor(tid, eid, cost, score) {
    this.tid = tid;
    this.eid = eid;
    this.cost = cost;
    this.score = score;
    this.alive = true;
  }
}

class Store {
  constructor() {
    this.reset();
  }

  reset() {
    this.exps = [];
    this.trials = [];
    this.expById = new Map();
    this.trialById = new Map();
    this.expSeq = 0;
  }

  addExp(eid, field, budget, difficulty) {
    if (this.expById.has(eid)) {
      return "DUP_ID";
    }
    if (this.exps.length >= MAX_EXP) {
      return "CAPACITY";
    }
    const e = new Experiment(eid, field, budget, difficulty);
    this.expSeq += 1;
    this.exps.push(e);
    this.expById.set(eid, e);
    return null;
  }

  getExp(eid) {
    const e = this.expById.get(eid);
    return e === undefined ? null : e;
  }

  addTrial(tid, eid, cost, score) {
    if (this.trialById.has(tid)) {
      return "DUP_ID";
    }
    if (this.trials.length >= MAX_TRIALS) {
      return "CAPACITY";
    }
    const e = this.expById.get(eid);
    if (e === undefined) {
      return "NO_EXP";
    }
    if (e.state !== 0) {
      return "STATE";
    }
    if (e.spent + cost > e.budget) {
      return "OVER_BUDGET";
    }
    const t = new Trial(tid, eid, cost, score);
    this.trials.push(t);
    this.trialById.set(tid, t);
    e.trialCount += 1;
    e.spent += cost;
    e.yieldSum += score;
    return null;
  }

  removeExp(eid) {
    const e = this.expById.get(eid);
    if (e === undefined || !e.alive) {
      return false;
    }
    for (const t of this.trials) {
      if (t.alive && t.eid === eid) {
        t.alive = false;
        this.trialById.delete(t.tid);
      }
    }
    e.alive = false;
    this.expById.delete(eid);
    return true;
  }

  removeTrial(tid) {
    const t = this.trialById.get(tid);
    if (t === undefined || !t.alive) {
      return false;
    }
    const e = this.expById.get(t.eid);
    if (e !== undefined) {
      e.trialCount -= 1;
      e.spent -= t.cost;
      e.yieldSum -= t.score;
    }
    t.alive = false;
    this.trialById.delete(tid);
    return true;
  }

  liveExps() {
    return this.exps.filter((e) => e.alive);
  }

  liveTrials() {
    return this.trials.filter((t) => t.alive);
  }
}

module.exports = { MAX_EXP, MAX_TRIALS, MAX_HISTORY, STATE_NAMES, Experiment, Trial, Store };
