"use strict";

const history = require("./history");
const parser = require("./parser");
const storeModule = require("./store");

const UPDATABLE = ["score", "host", "cat", "ts"];

function cmdAdd(store, args) {
  if (args.length !== 5) {
    return ["ERR E_CMD"];
  }
  const eid = parser.parseInteger(args[0], 1, parser.ID_MAX);
  if (eid === null) {
    return ["ERR E_ID"];
  }
  const host = args[1];
  if (!parser.validHost(host)) {
    return ["ERR E_HOST"];
  }
  const cat = args[2];
  if (!parser.validCategory(cat)) {
    return ["ERR E_CAT"];
  }
  const score = parser.parseInteger(args[3], parser.SCORE_MIN, parser.SCORE_MAX);
  if (score === null) {
    return ["ERR E_SCORE"];
  }
  const ts = parser.parseInteger(args[4], 0, parser.TS_MAX);
  if (ts === null) {
    return ["ERR E_TS"];
  }
  if (store.contains(eid)) {
    return ["ERR E_DUP"];
  }
  const event = new storeModule.Event(eid, host, cat, score, ts);
  store.add(event);
  history.record(store, "remove", event);
  return ["OK ADD " + String(eid)];
}

function cmdUpdate(store, args) {
  if (args.length !== 3) {
    return ["ERR E_CMD"];
  }
  const eid = parser.parseInteger(args[0], 1, parser.ID_MAX);
  if (eid === null) {
    return ["ERR E_ID"];
  }
  if (!store.contains(eid)) {
    return ["ERR E_NOENT"];
  }
  const field = args[1];
  if (UPDATABLE.indexOf(field) < 0) {
    return ["ERR E_FIELD"];
  }
  const raw = args[2];
  const fresh = store.get(eid).clone();
  if (field === "score") {
    const value = parser.parseInteger(raw, parser.SCORE_MIN, parser.SCORE_MAX);
    if (value === null) {
      return ["ERR E_SCORE"];
    }
    fresh.score = value;
  } else if (field === "ts") {
    const value = parser.parseInteger(raw, 0, parser.TS_MAX);
    if (value === null) {
      return ["ERR E_TS"];
    }
    fresh.ts = value;
  } else if (field === "host") {
    if (!parser.validHost(raw)) {
      return ["ERR E_HOST"];
    }
    fresh.host = raw;
  } else {
    if (!parser.validCategory(raw)) {
      return ["ERR E_CAT"];
    }
    fresh.cat = raw;
  }
  history.record(store, "restore", store.get(eid));
  store.replace(fresh);
  return ["OK UPDATE " + String(eid)];
}

function cmdDel(store, args) {
  if (args.length !== 1) {
    return ["ERR E_CMD"];
  }
  const eid = parser.parseInteger(args[0], 1, parser.ID_MAX);
  if (eid === null) {
    return ["ERR E_ID"];
  }
  if (!store.contains(eid)) {
    return ["ERR E_NOENT"];
  }
  history.record(store, "restore", store.get(eid));
  store.remove(eid);
  return ["OK DEL " + String(eid)];
}

module.exports = { UPDATABLE, cmdAdd, cmdUpdate, cmdDel };
