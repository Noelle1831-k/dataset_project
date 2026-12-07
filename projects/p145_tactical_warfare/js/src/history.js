"use strict";

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.records = [];
  }

  clear() {
    this.records = [];
  }

  push(record) {
    if (this.records.length >= MAX_HISTORY) {
      this.records = this.records.slice(1);
    }
    this.records.push(record);
  }

  empty() {
    return this.records.length === 0;
  }

  depth() {
    return this.records.length;
  }
}

function replay(bf, record) {
  if (record === null || record === undefined) {
    return false;
  }
  if (record.tag === "recruit") {
    bf.remove(record.snap[0]);
    return true;
  }
  if (record.tag === "move") {
    const unit = bf.get(record.uid);
    if (unit === null) {
      return false;
    }
    unit.x = record.px;
    unit.y = record.py;
    unit.active = record.pactive;
    return true;
  }
  if (record.tag === "act") {
    const attacker = bf.get(record.uid);
    if (attacker !== null) {
      attacker.active = record.attackerActive;
    }
    const snap = record.snap;
    if (!bf.exists(snap[0])) {
      bf.restore(snap);
    } else {
      const target = bf.get(snap[0]);
      target.hp = snap[5];
      target.x = snap[3];
      target.y = snap[4];
      target.active = snap[8];
    }
    if (record.killed) {
      bf.kills -= 1;
    }
    bf.tick -= 1;
    if (bf.tick < 0) {
      bf.tick = 0;
    }
    return true;
  }
  return false;
}

function undo(bf, history) {
  if (history.empty()) {
    return "ERR EMPTY_HISTORY";
  }
  const record = history.records.pop();
  if (!replay(bf, record)) {
    return "ERR EMPTY_HISTORY";
  }
  return "OK " + bf.tick;
}

module.exports = { History, replay, undo };
