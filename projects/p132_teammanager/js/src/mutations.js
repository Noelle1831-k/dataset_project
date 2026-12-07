"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function cmdInit(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return ["ERR ARG"];
  }
  const budget = parser.parseArg(tokens[1], 0, 100000000);
  const limit = parser.parseArg(tokens[2], 1, 30);
  if (budget === null || limit === null) {
    return ["ERR ARG"];
  }
  const fresh = store.newState(budget, limit);
  state.budget = fresh.budget;
  state.rosterLimit = fresh.rosterLimit;
  state.tick = 0;
  state.points = 0;
  state.wins = 0;
  state.draws = 0;
  state.losses = 0;
  state.matches = 0;
  state.players = [];
  history.reset();
  return ["OK INIT budget=" + budget + " roster=" + limit];
}

function cmdSign(state, tokens) {
  if (!parser.arity(tokens, 5)) {
    return ["ERR ARG"];
  }
  const pid = tokens[1];
  const role = parser.parseRole(tokens[2]);
  const skill = parser.parseArg(tokens[3], 1, 99);
  const salary = parser.parseArg(tokens[4], 1, 100000);
  if (!parser.validId(pid) || role === null || skill === null || salary === null) {
    return ["ERR ARG"];
  }
  if (store.findPlayer(state, pid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (state.players.length >= state.rosterLimit) {
    return ["ERR ROSTER_FULL"];
  }
  const cost = salary * 3;
  if (cost > state.budget) {
    return ["ERR BUDGET"];
  }
  history.push(state);
  state.budget -= cost;
  state.players.push(store.makePlayer(pid, role, skill, salary));
  return ["OK SIGN " + pid + " cost=" + cost + " budget=" + state.budget];
}

function cmdTrain(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return ["ERR ARG"];
  }
  const pid = tokens[1];
  const delta = parser.parseArg(tokens[2], 1, 20);
  if (!parser.validId(pid) || delta === null) {
    return ["ERR ARG"];
  }
  const player = store.findPlayer(state, pid);
  if (player === null) {
    return ["ERR NO_PLAYER"];
  }
  if (player.skill + delta > 99) {
    return ["ERR SKILL_MAX"];
  }
  const cost = delta * 250;
  if (cost > state.budget) {
    return ["ERR BUDGET"];
  }
  history.push(state);
  state.budget -= cost;
  player.skill += delta;
  const raised = player.fatigue + delta * 2;
  player.fatigue = raised < 100 ? raised : 100;
  return [
    "OK TRAIN " + pid + " skill=" + player.skill + " fatigue=" + player.fatigue + " cost=" + cost,
  ];
}

function cmdRelease(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return ["ERR ARG"];
  }
  const pid = tokens[1];
  if (!parser.validId(pid)) {
    return ["ERR ARG"];
  }
  const player = store.findPlayer(state, pid);
  if (player === null) {
    return ["ERR NO_PLAYER"];
  }
  const refund = Math.floor(player.salary / 2);
  history.push(state);
  state.players = state.players.filter((item) => item.id !== pid);
  state.budget += refund;
  return ["OK RELEASE " + pid + " refund=" + refund + " budget=" + state.budget];
}

function cmdMatch(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return ["ERR ARG"];
  }
  const opponent = parser.parseArg(tokens[1], 1, 100);
  if (opponent === null) {
    return ["ERR ARG"];
  }
  if (state.players.length < 3) {
    return ["ERR LINEUP"];
  }
  const power = store.teamPower(state);
  const foe = opponent * 10;
  const diff = power - foe;
  let result = "loss";
  let gain = 400;
  let points = 0;
  if (diff > 0) {
    result = "win";
    gain = 4000 + diff * 5;
    points = 3;
    state.wins += 1;
  } else if (diff === 0) {
    result = "draw";
    gain = 1500;
    points = 1;
    state.draws += 1;
  } else {
    state.losses += 1;
  }
  history.push(state);
  state.budget += gain;
  state.points += points;
  state.matches += 1;
  state.tick += 1;
  for (const player of state.players) {
    const raised = player.fatigue + 10;
    player.fatigue = raised < 100 ? raised : 100;
  }
  return [
    "OK MATCH " +
      result +
      " power=" +
      power +
      " foe=" +
      foe +
      " points=" +
      state.points +
      " budget=" +
      state.budget +
      " tick=" +
      state.tick,
  ];
}

function cmdUndo(state, tokens) {
  if (!parser.arity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const snapshot = history.pop();
  if (snapshot === null) {
    return ["ERR NO_UNDO"];
  }
  const restored = history.restore(state, snapshot);
  return [
    "OK UNDO tick=" + state.tick + " budget=" + state.budget + " players=" + restored,
  ];
}

module.exports = {
  cmdInit,
  cmdSign,
  cmdTrain,
  cmdRelease,
  cmdMatch,
  cmdUndo,
};
