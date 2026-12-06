"use strict";

const { Exercise } = require("./store");

function push(store, record) {
  store.history.push(record);
  if (store.history.length > 5000) {
    store.history.shift();
  }
  return store.history.length;
}

function recordAdd(ex) {
  return { kind: "add", exid: ex.exid };
}

function recordUpdate(snap) {
  return { kind: "update", snap: Object.assign({}, snap) };
}

function recordDelete(ex) {
  return { kind: "delete", snap: ex.snapshot() };
}

function recordGoal(goal, level, equip) {
  return { kind: "goal", goal: goal, level: level, equip: equip };
}

function recordLog(log) {
  return { kind: "log", log: log };
}

function applyInverse(store, record) {
  if (record.kind === "add") {
    store.remove(record.exid);
    return true;
  }
  if (record.kind === "update") {
    const snap = record.snap;
    const ex = store.get(snap.exid);
    if (ex === null) {
      return false;
    }
    ex.name = snap.name;
    ex.muscle = snap.muscle;
    ex.equip = snap.equip;
    ex.intensity = snap.intensity;
    ex.minutes = snap.minutes;
    ex.sets = snap.sets;
    ex.cal = snap.cal;
    return true;
  }
  if (record.kind === "delete") {
    const snap = record.snap;
    if (store.get(snap.exid) !== null) {
      return false;
    }
    store.add(new Exercise(snap.exid, snap.name, snap.muscle, snap.equip,
      snap.intensity, snap.minutes, snap.sets, snap.cal));
    return true;
  }
  if (record.kind === "goal") {
    store.goal = record.goal;
    store.level = record.level;
    store.equip = record.equip;
    return true;
  }
  if (record.kind === "log") {
    for (let i = store.logs.length - 1; i >= 0; i -= 1) {
      if (store.logs[i] === record.log) {
        store.logs.splice(i, 1);
        return true;
      }
    }
    return false;
  }
  return false;
}

function undo(store, count) {
  let done = 0;
  let remaining = count;
  while (remaining > 0 && store.history.length > 0) {
    const record = store.history.pop();
    applyInverse(store, record);
    done += 1;
    remaining -= 1;
  }
  return done;
}

module.exports = {
  push, recordAdd, recordUpdate, recordDelete, recordGoal, recordLog,
  applyInverse, undo
};
