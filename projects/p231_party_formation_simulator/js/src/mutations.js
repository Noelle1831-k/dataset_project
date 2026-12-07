"use strict";

const { MAX_HEROES, parseInteger, statOk, validId, validName, validRole } = require("./parser");
const { Hero } = require("./store");

function addHero(store, history, args) {
  if (args.length !== 6) {
    return ["ERR ARGS"];
  }
  const hid = args[0];
  const role = args[1];
  if (!validId(hid)) {
    return ["ERR ID"];
  }
  if (!validRole(role)) {
    return ["ERR ROLE"];
  }
  const atk = parseInteger(args[2]);
  const dfn = parseInteger(args[3]);
  const util = parseInteger(args[4]);
  if (!(atk.ok && dfn.ok && util.ok)) {
    return ["ERR STAT"];
  }
  if (!(statOk(atk.value) && statOk(dfn.value) && statOk(util.value))) {
    return ["ERR STAT"];
  }
  if (!validName(args[5])) {
    return ["ERR NAME"];
  }
  if (store.find(hid) !== null) {
    return ["ERR DUP"];
  }
  if (store.count() >= MAX_HEROES) {
    return ["ERR FULL"];
  }
  history.record(store);
  store.add(new Hero(hid, role, atk.value, dfn.value, util.value, args[5]));
  return ["OK ADD " + hid];
}

function updateHero(store, history, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const hid = args[0];
  const field = args[1];
  const value = args[2];
  if (!validId(hid)) {
    return ["ERR ID"];
  }
  const hero = store.find(hid);
  if (hero === null) {
    return ["ERR NOENT"];
  }
  if (field === "role") {
    if (!validRole(value)) {
      return ["ERR ROLE"];
    }
    history.record(store);
    hero.role = value;
  } else if (field === "name") {
    if (!validName(value)) {
      return ["ERR NAME"];
    }
    history.record(store);
    hero.name = value;
  } else if (field === "atk" || field === "defn" || field === "util") {
    const parsed = parseInteger(value);
    if (!parsed.ok || !statOk(parsed.value)) {
      return ["ERR STAT"];
    }
    history.record(store);
    if (field === "atk") {
      hero.atk = parsed.value;
    } else if (field === "defn") {
      hero.dfn = parsed.value;
    } else {
      hero.util = parsed.value;
    }
  } else {
    return ["ERR FIELD"];
  }
  store.clearFormation();
  return ["OK UPD " + hid + " " + field];
}

function deleteHero(store, history, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const hid = args[0];
  if (!validId(hid)) {
    return ["ERR ID"];
  }
  if (store.find(hid) === null) {
    return ["ERR NOENT"];
  }
  history.record(store);
  store.remove(hid);
  return ["OK DEL " + hid];
}

module.exports = { addHero, updateHero, deleteHero };
