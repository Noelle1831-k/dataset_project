"use strict";

const { makeUnit } = require("./store");
const { isAlphaNum, parseInteger } = require("./parser");

const KINDS = ["INF", "ARM", "AIR", "SEA"];

function opAdd(store, args) {
  if (args.length !== 5 && args.length !== 6) {
    return "ERR ARG";
  }
  const uid = args[0];
  const name = args[1];
  const kind = args[2];
  let want = "ACTIVE";
  if (args.length === 6) {
    want = args[5];
    if (want !== "ACTIVE" && want !== "RESERVE") {
      return "ERR ARG";
    }
  }
  if (!uid || uid.length > 16 || !isAlphaNum(uid)) {
    return "ERR ARG";
  }
  if (!name || name.length > 16 || !isAlphaNum(name)) {
    return "ERR ARG";
  }
  if (KINDS.indexOf(kind) < 0) {
    return "ERR ARG";
  }
  const power = parseInteger(args[3]);
  const cost = parseInteger(args[4]);
  if (power === null || cost === null) {
    return "ERR ARG";
  }
  if (power < 0 || power > 1000 || cost < 0 || cost > 1000000) {
    return "ERR RANGE";
  }
  if (store.has(uid)) {
    return "ERR DUP";
  }
  if (cost > store.budget) {
    return "ERR BUDGET";
  }
  store.budget -= cost;
  const unit = makeUnit(uid, name, kind, power, cost);
  unit.status = want;
  store.add(unit);
  return "OK ADD " + uid;
}

function opUpdate(store, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const power = parseInteger(args[1]);
  const cost = parseInteger(args[2]);
  if (power === null || cost === null) {
    return "ERR ARG";
  }
  if (power < 0 || power > 1000 || cost < 0 || cost > 1000000) {
    return "ERR RANGE";
  }
  const unit = store.get(args[0]);
  if (unit === null) {
    return "ERR NOENT";
  }
  if (unit.status === "RETIRED") {
    return "ERR STATE";
  }
  const delta = cost - unit.cost;
  if (delta > store.budget) {
    return "ERR BUDGET";
  }
  store.budget -= delta;
  unit.power = power;
  unit.cost = cost;
  return "OK UPDATE " + unit.uid;
}

function opDelete(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const unit = store.get(args[0]);
  if (unit === null) {
    return "ERR NOENT";
  }
  store.remove(unit.uid);
  store.budget += unit.cost;
  return "OK DEL " + unit.uid;
}

function opStep(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const step = parseInteger(args[0]);
  if (step === null) {
    return "ERR ARG";
  }
  if (step < 1 || step > 1000) {
    return "ERR RANGE";
  }
  let retired = 0;
  for (let i = 0; i < step; i += 1) {
    store.tick += 1;
    retired += advance(store);
  }
  return "OK STEP " + step + " " + retired;
}

function advance(store) {
  let retired = 0;
  for (const uid of store.ids()) {
    const unit = store.units.get(uid);
    if (unit.status === "ACTIVE") {
      if (unit.power < 1000) {
        unit.power += 1;
      }
    } else if (unit.status === "RESERVE") {
      if (store.tick % 2 === 0) {
        if (unit.power < 1000) {
          unit.power += 1;
        }
      } else if (store.budget >= 1) {
        store.budget -= 1;
      } else {
        store.budget = 0;
        unit.status = "RETIRED";
        unit.power = 0;
        retired += 1;
      }
    }
  }
  return retired;
}

module.exports = { opAdd, opUpdate, opDelete, opStep, advance };
