"use strict";

const parser = require("./parser");
const store = require("./store");

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function cmdInit(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const parsed = parser.parsePositive(tokens[1], 1, parser.MAX_BOARD);
  if (!parsed.ok) {
    return ["ERR RANGE"];
  }
  store.resetState(state, parsed.value);
  return ["OK INIT " + parsed.value];
}

function cmdSeed(state, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const pos = parser.parsePositive(tokens[1], 0, state.n - 1);
  if (!pos.ok) {
    return ["ERR RANGE"];
  }
  const value = parser.parsePositive(tokens[2], 0, parser.MAX_CELL);
  if (!value.ok) {
    return ["ERR RANGE"];
  }
  const previous = store.cellValue(state, pos.value);
  state.history.push({ kind: "SEED", cell: pos.value, value: previous });
  store.setCell(state, pos.value, value.value);
  state.tick += 1;
  return ["OK SEED " + pos.value + " " + value.value];
}

function cmdAdd(state, tokens) {
  if (tokens.length !== 4) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const pid = tokens[1];
  if (!parser.isIdentifier(pid)) {
    return ["ERR ARG"];
  }
  const pos = parser.parsePositive(tokens[2], 0, state.n - 1);
  if (!pos.ok) {
    return ["ERR RANGE"];
  }
  const res = parser.parsePositive(tokens[3], 0, parser.MAX_RESOURCE);
  if (!res.ok) {
    return ["ERR RANGE"];
  }
  if (store.getPlayer(state, pid) !== null) {
    return ["ERR DUP"];
  }
  store.addPlayer(state, pid, pos.value, res.value);
  state.history.push({ kind: "ADD", id: pid });
  state.tick += 1;
  return ["OK ADD " + pid + " " + pos.value + " " + res.value];
}

function cmdMove(state, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const pid = tokens[1];
  if (!parser.isIdentifier(pid)) {
    return ["ERR ARG"];
  }
  const player = store.getPlayer(state, pid);
  if (player === null) {
    return ["ERR NOTFOUND"];
  }
  const parsed = parser.parseInteger(tokens[2]);
  if (!parsed.ok) {
    return ["ERR ARG"];
  }
  if (parsed.value === 0 || Math.abs(parsed.value) > parser.MAX_STEPS) {
    return ["ERR RANGE"];
  }
  const cost = Math.abs(parsed.value) * 2;
  if (cost > player.res) {
    return ["ERR RESOURCE"];
  }
  const target = clamp(player.pos + parsed.value, 0, state.n - 1);
  const gain = store.cellValue(state, target);
  state.history.push({
    kind: "MOVE",
    id: pid,
    pos: player.pos,
    res: player.res,
    score: player.score,
    cell: target,
    value: gain,
  });
  store.collectCell(state, target);
  player.pos = target;
  player.res = player.res - cost;
  player.score = player.score + gain;
  state.tick += 1;
  return ["OK MOVE " + pid + " " + target + " " + gain + " " + player.res];
}

function cmdAct(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const pid = tokens[1];
  if (!parser.isIdentifier(pid)) {
    return ["ERR ARG"];
  }
  const player = store.getPlayer(state, pid);
  if (player === null) {
    return ["ERR NOTFOUND"];
  }
  const gain = store.cellValue(state, player.pos);
  if (gain === 0) {
    return ["ERR EMPTY"];
  }
  if (player.res < 1) {
    return ["ERR RESOURCE"];
  }
  state.history.push({
    kind: "ACT",
    id: pid,
    score: player.score,
    cell: player.pos,
    value: gain,
  });
  store.collectCell(state, player.pos);
  player.res = player.res - 1;
  player.score = player.score + gain;
  state.tick += 1;
  return ["OK ACT " + pid + " " + gain + " " + player.score];
}

module.exports = { clamp, cmdInit, cmdSeed, cmdAdd, cmdMove, cmdAct };
