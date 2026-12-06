"use strict";

const { AppError, needArgs, parseIntStrict, parseName, parseStatus } = require("./parser");
const { Routine } = require("./store");

function add(store, history, argv) {
  needArgs(argv, 5);
  const rid = argv[0];
  const name = parseName(argv[1]);
  const duration = parseIntStrict(argv[2], 1, 1440);
  const priority = parseIntStrict(argv[3], 1, 5);
  const energy = parseIntStrict(argv[4], 1, 100);
  if (!/^[A-Za-z0-9_]{1,16}$/.test(rid)) {
    throw new AppError("ERR ID");
  }
  if (store.has(rid)) {
    throw new AppError("ERR DUP");
  }
  history.record("ADD", store);
  store.insert(new Routine(rid, name, duration, priority, energy));
  return "OK ADD " + rid;
}

function update(store, history, argv) {
  needArgs(argv, 4);
  const item = store.get(argv[0]);
  const duration = parseIntStrict(argv[1], 1, 1440);
  const priority = parseIntStrict(argv[2], 1, 5);
  const energy = parseIntStrict(argv[3], 1, 100);
  history.record("UPD", store);
  item.duration = duration;
  item.priority = priority;
  item.energy = energy;
  store.touch();
  return "OK UPD " + item.rid;
}

function remove(store, history, argv) {
  needArgs(argv, 1);
  const item = store.get(argv[0]);
  history.record("DEL", store);
  store.remove(item.rid);
  return "OK DEL " + item.rid;
}

function log(store, history, argv) {
  needArgs(argv, 3);
  const item = store.get(argv[0]);
  const completed = parseStatus(argv[1]);
  const actual = parseIntStrict(argv[2], 0, 1440);
  history.record("LOG", store);
  if (completed) {
    item.ok += 1;
    item.streak += 1;
    item.totalMin += actual;
  } else {
    item.skip += 1;
    item.streak = 0;
  }
  return "OK LOG " + item.rid + " " + item.streak;
}

function undo(store, history) {
  const label = history.undo(store);
  if (label === null) {
    throw new AppError("ERR EMPTY");
  }
  return "OK UNDO " + label;
}

module.exports = { add, update, remove, log, undo };
