const { err, parseStrictInt } = require("./parser");
const { copyPlay } = require("./store");

class History {
  constructor() {
    this.records = [];
  }

  reset() {
    this.records = [];
  }

  record(op, play) {
    this.records.push({ op: op, play: copyPlay(play) });
  }

  depth() {
    return this.records.length;
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }
}

function applyInverse(store, record) {
  const op = record.op;
  const play = record.play;
  if (op === "ADD") {
    const idx = store.indexOf(play.id);
    if (idx < 0) {
      return 0;
    }
    store.removeAt(idx);
    return 1;
  }
  if (op === "UPD") {
    const idx = store.indexOf(play.id);
    if (idx < 0) {
      return 0;
    }
    const live = store.plays[idx];
    live.points = play.points;
    live.risk = play.risk;
    return 1;
  }
  if (op === "DEL") {
    if (store.has(play.id)) {
      return 0;
    }
    if (store.atCapacity()) {
      return 0;
    }
    store.insert(copyPlay(play));
    return 1;
  }
  return 0;
}

function undo(store, hist, k) {
  if (k < 1 || k > hist.depth()) {
    return { reverted: 0, ok: false };
  }
  let reverted = 0;
  let remaining = k;
  while (remaining > 0) {
    const record = hist.pop();
    if (record === null) {
      break;
    }
    reverted += applyInverse(store, record);
    remaining -= 1;
  }
  return { reverted: reverted, ok: true };
}

function doUndo(store, hist, fields) {
  if (fields.length !== 2) {
    return err("SYNTAX");
  }
  const k = parseStrictInt(fields[1]);
  if (k === null) {
    return err("ARG");
  }
  if (k < 1 || k > 100000) {
    return err("RANGE");
  }
  const result = undo(store, hist, k);
  if (!result.ok) {
    return err("UNDO");
  }
  return "OK UNDO " + result.reverted;
}

module.exports = { History, applyInverse, undo, doUndo };
