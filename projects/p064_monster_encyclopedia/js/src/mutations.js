"use strict";

const P = require("./parser");
const S = require("./store");

function idError(token) {
  const value = P.parseUint(token);
  if (value === null) {
    return { value: null, code: "ARG" };
  }
  if (value < 1 || value > 9999) {
    return { value: null, code: "DOMAIN" };
  }
  return { value: value, code: null };
}

function addMonster(state, args) {
  if (args.length !== 9) {
    return { code: "ERR", payload: "ARG", entry: null };
  }
  const id = idError(args[0]);
  if (id.code !== null) {
    return { code: "ERR", payload: id.code, entry: null };
  }
  if (!P.isWord(args[1], P.NAME_MAX)) {
    return { code: "ERR", payload: "ARG", entry: null };
  }
  if (!P.isWord(args[2], P.FAMILY_MAX)) {
    return { code: "ERR", payload: "ARG", entry: null };
  }
  const bounds = [[1, 10], [1, 99999], [0, 9999], [0, 9999], [0, 9999]];
  const numbers = [];
  for (let slot = 0; slot < 5; slot += 1) {
    const raw = args[3 + slot];
    const value = P.parseUint(raw);
    if (value === null) {
      return { code: "ERR", payload: "ARG", entry: null };
    }
    if (value < bounds[slot][0] || value > bounds[slot][1]) {
      return { code: "ERR", payload: "DOMAIN", entry: null };
    }
    numbers.push(value);
  }
  if (!P.isWord(args[8], P.WEAK_MAX)) {
    return { code: "ERR", payload: "ARG", entry: null };
  }
  if (S.find(state, id.value) !== null) {
    return { code: "ERR", payload: "DUP", entry: null };
  }
  if (S.isFull(state)) {
    return { code: "ERR", payload: "FULL", entry: null };
  }
  const mon = new S.Monster(id.value, args[1], args[2], numbers[0], numbers[1],
    numbers[2], numbers[3], numbers[4], args[8]);
  S.insert(state, mon);
  state.version += 1;
  return { code: "OK", payload: "ADD " + id.value + " " + S.threatScore(mon), entry: null };
}

function validateValue(field, raw) {
  if (field === "name" || field === "family" || field === "weakness") {
    const limit = P.fieldWordLimit(field);
    if (!P.isWord(raw, limit)) {
      return { value: null, code: "ARG" };
    }
    return { value: raw, code: null };
  }
  const value = P.parseUint(raw);
  const bound = P.fieldBounds(field);
  if (value === null) {
    return { value: null, code: "ARG" };
  }
  if (value < bound[0] || value > bound[1]) {
    return { value: null, code: "DOMAIN" };
  }
  return { value: value, code: null };
}

function applyUpdate(mon, field, value) {
  if (field === "name") {
    mon.name = value;
  } else if (field === "family") {
    mon.family = value;
  } else if (field === "tier") {
    mon.tier = value;
  } else if (field === "hp") {
    mon.hp = value;
  } else if (field === "atk") {
    mon.atk = value;
  } else if (field === "def") {
    mon.dfn = value;
  } else if (field === "reward") {
    mon.reward = value;
  } else {
    mon.weakness = value;
  }
}

function readField(mon, field) {
  if (field === "name") {
    return mon.name;
  }
  if (field === "family") {
    return mon.family;
  }
  if (field === "tier") {
    return String(mon.tier);
  }
  if (field === "hp") {
    return String(mon.hp);
  }
  if (field === "atk") {
    return String(mon.atk);
  }
  if (field === "def") {
    return String(mon.dfn);
  }
  if (field === "reward") {
    return String(mon.reward);
  }
  return mon.weakness;
}

function updateMonster(state, args) {
  if (args.length !== 3) {
    return { code: "ERR", payload: "ARG", entry: null };
  }
  const id = idError(args[0]);
  if (id.code !== null) {
    return { code: "ERR", payload: id.code, entry: null };
  }
  const field = args[1];
  if (!P.isField(field)) {
    return { code: "ERR", payload: "FIELD", entry: null };
  }
  const mon = S.find(state, id.value);
  if (mon === null) {
    return { code: "ERR", payload: "NOENT", entry: null };
  }
  const checked = validateValue(field, args[2]);
  if (checked.code !== null) {
    return { code: "ERR", payload: checked.code, entry: null };
  }
  const entry = { op: "UPDATE", mid: id.value, field: field, old: readField(mon, field) };
  applyUpdate(mon, field, checked.value);
  state.version += 1;
  return { code: "OK", payload: "UPDATE " + id.value + " " + field + " " + args[2], entry: entry };
}

function defeatMonster(state, args) {
  if (args.length !== 1) {
    return { code: "ERR", payload: "ARG", entry: null };
  }
  const id = idError(args[0]);
  if (id.code !== null) {
    return { code: "ERR", payload: id.code, entry: null };
  }
  const mon = S.find(state, id.value);
  if (mon === null) {
    return { code: "ERR", payload: "NOENT", entry: null };
  }
  if (mon.defeated) {
    return { code: "ERR", payload: "ALREADY", entry: null };
  }
  mon.defeated = true;
  state.defeats += 1;
  state.totalReward += mon.reward;
  state.version += 1;
  const entry = { op: "DEFEAT", mid: id.value, reward: mon.reward };
  const payload = "DEFEAT " + id.value + " " + mon.reward + " " + state.totalReward;
  return { code: "OK", payload: payload, entry: entry };
}

module.exports = {
  idError: idError,
  addMonster: addMonster,
  validateValue: validateValue,
  applyUpdate: applyUpdate,
  readField: readField,
  updateMonster: updateMonster,
  defeatMonster: defeatMonster,
};
