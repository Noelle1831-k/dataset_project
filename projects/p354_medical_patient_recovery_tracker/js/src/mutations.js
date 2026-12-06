"use strict";

const { toInt, inRange, validPlan, validKind } = require("./parser");
const {
  makePatient, scoreOf, LOW_AGE, HIGH_AGE, LOW_BP, HIGH_BP,
} = require("./store");

function snapshot(record) {
  if (record === null || record === undefined) {
    return null;
  }
  const copy = {};
  for (const key of Object.keys(record)) {
    copy[key] = record[key];
  }
  return copy;
}

function cmdAdd(store, args) {
  if (args.length !== 7) {
    return { status: "ERR ARGS", entry: null };
  }
  const pid = args[0];
  const name = args[1];
  const age = toInt(args[2]);
  const plan = args[3];
  const adh = toInt(args[4]);
  const phy = toInt(args[5]);
  const fol = toInt(args[6]);
  if (age === null || adh === null || phy === null || fol === null) {
    return { status: "ERR ARGS", entry: null };
  }
  if (!validPlan(plan)) {
    return { status: "ERR PLAN", entry: null };
  }
  if (!inRange(age, LOW_AGE, HIGH_AGE)) {
    return { status: "ERR RANGE", entry: null };
  }
  for (const value of [adh, phy, fol]) {
    if (!inRange(value, LOW_BP, HIGH_BP)) {
      return { status: "ERR RANGE", entry: null };
    }
  }
  if (store.has(pid)) {
    return { status: "ERR DUP", entry: null };
  }
  const record = makePatient(pid, name, age, plan, adh, phy, fol);
  store.insert(record);
  return { status: "OK", entry: { kind: "add", id: pid, record: null } };
}

function cmdMilestone(store, args) {
  if (args.length !== 3) {
    return { status: "ERR ARGS", entry: null };
  }
  const pid = args[0];
  const kind = args[1];
  const value = toInt(args[2]);
  if (value === null) {
    return { status: "ERR ARGS", entry: null };
  }
  if (!validKind(kind)) {
    return { status: "ERR KIND", entry: null };
  }
  if (!inRange(value, LOW_BP, HIGH_BP)) {
    return { status: "ERR RANGE", entry: null };
  }
  const record = store.get(pid);
  if (record === null) {
    return { status: "ERR NOENT", entry: null };
  }
  const entry = { kind: "set", id: pid, record: snapshot(record) };
  record[kind] = value;
  return { status: "OK", entry: entry };
}

function cmdUpdate(store, args) {
  if (args.length !== 3) {
    return { status: "ERR ARGS", entry: null };
  }
  const pid = args[0];
  const field = args[1];
  const raw = args[2];
  const record = store.get(pid);
  if (field === "name") {
    if (record === null) {
      return { status: "ERR NOENT", entry: null };
    }
    const entry = { kind: "set", id: pid, record: snapshot(record) };
    record.name = raw;
    return { status: "OK", entry: entry };
  }
  if (field === "age") {
    const value = toInt(raw);
    if (value === null) {
      return { status: "ERR ARGS", entry: null };
    }
    if (!inRange(value, LOW_AGE, HIGH_AGE)) {
      return { status: "ERR RANGE", entry: null };
    }
    if (record === null) {
      return { status: "ERR NOENT", entry: null };
    }
    const entry = { kind: "set", id: pid, record: snapshot(record) };
    record.age = value;
    return { status: "OK", entry: entry };
  }
  if (field === "plan") {
    if (!validPlan(raw)) {
      return { status: "ERR PLAN", entry: null };
    }
    if (record === null) {
      return { status: "ERR NOENT", entry: null };
    }
    const entry = { kind: "set", id: pid, record: snapshot(record) };
    record.plan = raw;
    return { status: "OK", entry: entry };
  }
  return { status: "ERR FIELD", entry: null };
}

function cmdDelete(store, args) {
  if (args.length !== 1) {
    return { status: "ERR ARGS", entry: null };
  }
  const pid = args[0];
  const record = store.get(pid);
  if (record === null) {
    return { status: "ERR NOENT", entry: null };
  }
  const entry = { kind: "del", id: pid, record: snapshot(record) };
  store.remove(pid);
  return { status: "OK", entry: entry };
}

function describe(record) {
  const parts = [record.id, record.name, String(record.age), record.plan];
  parts.push(String(scoreOf(record)));
  return parts.join(" ");
}

module.exports = { snapshot, cmdAdd, cmdMilestone, cmdUpdate, cmdDelete, describe };
