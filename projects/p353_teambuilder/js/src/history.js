"use strict";

const { cloneMatches, cloneRoster } = require("./store");

const MAX_HISTORY = 64;

function begin(state, cmd, arg) {
  const snapshot = {
    budget: state.budget,
    tick: state.tick,
    roster: cloneRoster(state),
    matches: cloneMatches(state),
    logLen: state.log.length,
    cmd: cmd,
    arg: arg,
  };
  state.history.push(snapshot);
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
  return snapshot;
}

function commit(state) {
  if (state.history.length === 0) {
    return;
  }
  const snapshot = state.history[state.history.length - 1];
  state.log.push({
    seq: state.log.length + 1,
    tick: state.tick,
    cmd: snapshot.cmd,
    arg: snapshot.arg,
  });
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const snapshot = state.history.pop();
  state.budget = snapshot.budget;
  state.tick = snapshot.tick;
  state.roster = snapshot.roster;
  state.matches = snapshot.matches.map((entry) => entry.slice());
  state.log.length = snapshot.logLen;
  return [snapshot.cmd, snapshot.arg];
}

function logLines(state) {
  const lines = [];
  for (const entry of state.log) {
    lines.push(`LOG ${entry.seq} ${entry.tick} ${entry.cmd} ${entry.arg}`);
  }
  lines.push(`END ${state.log.length}`);
  return lines;
}

function historyDepth(state) {
  return state.history.length;
}

module.exports = { MAX_HISTORY, begin, commit, undo, logLines, historyDepth };
