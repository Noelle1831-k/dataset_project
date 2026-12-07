"use strict";

const parser = require("./parser");

const FIELD_DOMAINS = {
  dur: [1, 1440],
  deadline: [1, 365],
  prio: [1, 5],
};

function cmdAdd(store, history, args) {
  if (args.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const tid = args[0];
  const name = args[1];
  if (!parser.isValidId(tid) || !parser.isValidName(name)) {
    return ["ERR ARG"];
  }
  const dur = parser.parseIntStrict(args[2]);
  const deadline = parser.parseIntStrict(args[3]);
  const prio = parser.parseIntStrict(args[4]);
  if (dur === null || deadline === null || prio === null) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(dur, 1, 1440) || !parser.inRange(deadline, 1, 365)) {
    return ["ERR RANGE"];
  }
  if (!parser.inRange(prio, 1, 5)) {
    return ["ERR RANGE"];
  }
  if (store.indexOf(tid) >= 0) {
    return ["ERR DUP"];
  }
  if (store.isFull()) {
    return ["ERR FULL"];
  }
  history.record(store);
  store.add(tid, name, dur, deadline, prio);
  return ["ADD OK " + tid + " " + store.count()];
}

function cmdUpdate(store, history, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const tid = args[0];
  const field = args[1];
  if (!parser.isValidId(tid)) {
    return ["ERR ARG"];
  }
  if (!Object.prototype.hasOwnProperty.call(FIELD_DOMAINS, field)) {
    return ["ERR ARG"];
  }
  const value = parser.parseIntStrict(args[2]);
  if (value === null) {
    return ["ERR ARG"];
  }
  const domain = FIELD_DOMAINS[field];
  if (!parser.inRange(value, domain[0], domain[1])) {
    return ["ERR RANGE"];
  }
  const task = store.find(tid);
  if (task === null) {
    return ["ERR NOTFOUND"];
  }
  history.record(store);
  if (field === "dur") {
    task.dur = value;
  } else if (field === "deadline") {
    task.deadline = value;
  } else {
    task.prio = value;
  }
  return ["UPD OK " + tid + " " + store.count()];
}

function cmdDelete(store, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const tid = args[0];
  if (!parser.isValidId(tid)) {
    return ["ERR ARG"];
  }
  const position = store.indexOf(tid);
  if (position < 0) {
    return ["ERR NOTFOUND"];
  }
  history.record(store);
  store.removeAt(position);
  return ["DEL OK " + tid + " " + store.count()];
}

function cmdUndo(store, history, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  if (!history.undo(store)) {
    return ["ERR NO_HISTORY"];
  }
  return ["UNDO OK " + store.count()];
}

module.exports = {
  FIELD_DOMAINS,
  cmdAdd,
  cmdUpdate,
  cmdDelete,
  cmdUndo,
};
