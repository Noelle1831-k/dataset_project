"use strict";

const parser = require("./parser");

function needReady(store) {
  if (!store.ready) {
    return ["ERR INIT"];
  }
  return null;
}

function doInit(store, hist, tok) {
  if (!parser.arity(tok, 3)) {
    return ["ERR ARG"];
  }
  const rooms = parser.toIntRange(tok[1], 1, 40);
  if (!rooms.ok) {
    return ["ERR RANGE"];
  }
  const gold = parser.toIntRange(tok[2], 0, 100000);
  if (!gold.ok) {
    return ["ERR RANGE"];
  }
  store.reset(rooms.value, gold.value);
  hist.clear();
  return ["OK INIT " + String(rooms.value) + " " + String(gold.value)];
}

function doAdd(store, hist, tok) {
  const guard = needReady(store);
  if (guard !== null) {
    return guard;
  }
  if (!parser.arity(tok, 5)) {
    return ["ERR ARG"];
  }
  const room = parser.parseRoom(tok[1], store.rooms);
  if (!room.ok) {
    return ["ERR RANGE"];
  }
  if (!parser.isKind(tok[2])) {
    return ["ERR KIND"];
  }
  const diff = parser.toIntRange(tok[3], 1, 100);
  if (!diff.ok) {
    return ["ERR RANGE"];
  }
  const reward = parser.toIntRange(tok[4], 0, 5000);
  if (!reward.ok) {
    return ["ERR RANGE"];
  }
  hist.push("ADD", store.snapshot());
  const pid = store.add(room.value, tok[2], diff.value, reward.value);
  return ["OK ADD " + String(pid)];
}

function doHint(store, hist, tok) {
  const guard = needReady(store);
  if (guard !== null) {
    return guard;
  }
  if (!parser.arity(tok, 2)) {
    return ["ERR ARG"];
  }
  const parsed = parser.toInt(tok[1]);
  if (!parsed.ok || parsed.value < 1) {
    return ["ERR ARG"];
  }
  const puzzle = store.find(parsed.value);
  if (puzzle === null) {
    return ["ERR ID"];
  }
  if (puzzle.solved === 1) {
    return ["ERR SOLVED"];
  }
  if (puzzle.hints >= 3) {
    return ["ERR HINTS"];
  }
  if (store.gold < 5) {
    return ["ERR GOLD"];
  }
  hist.push("HINT", store.snapshot());
  puzzle.hints += 1;
  store.gold -= 5;
  return ["OK HINT " + String(parsed.value) + " " + String(puzzle.hints) + " " + String(store.gold)];
}

function doSolve(store, hist, tok) {
  const guard = needReady(store);
  if (guard !== null) {
    return guard;
  }
  if (!parser.arity(tok, 2)) {
    return ["ERR ARG"];
  }
  const parsed = parser.toInt(tok[1]);
  if (!parsed.ok || parsed.value < 1) {
    return ["ERR ARG"];
  }
  const puzzle = store.find(parsed.value);
  if (puzzle === null) {
    return ["ERR ID"];
  }
  if (puzzle.solved === 1) {
    return ["ERR SOLVED"];
  }
  if (puzzle.room !== store.room) {
    return ["ERR ROOM"];
  }
  const cost = Math.floor(puzzle.difficulty / 2) + puzzle.hints * 3;
  if (store.gold < cost) {
    return ["ERR GOLD"];
  }
  const denom = puzzle.difficulty + puzzle.hints * 2 + 1;
  const gain = Math.floor((puzzle.reward * 100 + puzzle.difficulty * 5) / denom);
  hist.push("SOLVE", store.snapshot());
  puzzle.solved = 1;
  store.gold = store.gold - cost + puzzle.reward;
  store.score += gain;
  return ["OK SOLVE " + String(parsed.value) + " " + String(gain) + " " + String(store.gold)];
}

function doMove(store, hist, tok) {
  const guard = needReady(store);
  if (guard !== null) {
    return guard;
  }
  if (!parser.arity(tok, 2)) {
    return ["ERR ARG"];
  }
  const target = parser.parseRoom(tok[1], store.rooms);
  if (!target.ok) {
    return ["ERR RANGE"];
  }
  if (target.value === store.room) {
    return ["ERR SAME"];
  }
  let distance = target.value - store.room;
  if (distance < 0) {
    distance = -distance;
  }
  const cost = distance * 2;
  if (store.gold < cost) {
    return ["ERR GOLD"];
  }
  hist.push("MOVE", store.snapshot());
  store.gold -= cost;
  store.moves += 1;
  store.room = target.value;
  return ["OK MOVE " + String(target.value) + " " + String(cost) + " " + String(store.gold)];
}

module.exports = { doInit, doAdd, doHint, doSolve, doMove };
