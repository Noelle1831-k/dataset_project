"use strict";

const ACTIVE = "ACTIVE";
const PAUSED = "PAUSED";
const FINISHED = "FINISHED";
const STATES = [ACTIVE, PAUSED, FINISHED];

function createTimer(ident, phase, turns, budget, alert) {
  return {
    ident,
    phase,
    turns,
    budget,
    alert,
    used: 0,
    elapsed: 0,
    alerts: 0,
    flagged: false,
    status: ACTIVE,
    totalTurns: turns,
  };
}

function remaining(timer) {
  const left = timer.budget - timer.used;
  return left > 0 ? left : 0;
}

function snapshot(timer) {
  return timer === null ? null : { ...timer };
}

function restore(data) {
  return data === null ? null : { ...data };
}

function hold(timer) {
  if (timer.status !== ACTIVE) {
    return false;
  }
  timer.status = PAUSED;
  return true;
}

function resume(timer) {
  if (timer.status !== PAUSED) {
    return false;
  }
  timer.status = ACTIVE;
  return true;
}

function endTurn(timer) {
  if (timer.status === FINISHED || timer.turns <= 0) {
    return false;
  }
  timer.turns -= 1;
  timer.used = 0;
  timer.flagged = false;
  if (timer.turns === 0) {
    timer.status = FINISHED;
  }
  return true;
}

function consume(timer, seconds) {
  if (timer.status !== ACTIVE) {
    return null;
  }
  timer.used += seconds;
  timer.elapsed += seconds;
  let ended = 0;
  while (timer.used >= timer.budget && timer.turns > 0) {
    timer.used -= timer.budget;
    timer.turns -= 1;
    timer.flagged = false;
    ended += 1;
    if (timer.turns === 0) {
      timer.status = FINISHED;
      timer.used = 0;
      break;
    }
  }
  let alerted = false;
  if (timer.status === ACTIVE && !timer.flagged && remaining(timer) <= timer.alert) {
    timer.flagged = true;
    timer.alerts += 1;
    alerted = true;
  }
  return { ended, alerted };
}

module.exports = {
  ACTIVE, PAUSED, FINISHED, STATES,
  createTimer, remaining, snapshot, restore, hold, resume, endTurn, consume,
};
