"use strict";

const parser = require("./parser");
const history = require("./history");
const query = require("./query");
const { Event } = require("./store");

function doAdd(store, parts) {
  if (parts.length !== 5) {
    return "ERR SYNTAX";
  }
  const eid = parts[1];
  const src = parts[2];
  if (!parser.validId(eid) || !parser.validId(src)) {
    return "ERR ARG";
  }
  const pair = parser.parseSevConf(parts[3], parts[4]);
  if (pair === null) {
    return "ERR ARG";
  }
  if (store.get(eid) !== undefined) {
    return "ERR EXISTS";
  }
  if (store.total() >= store.limit) {
    return "ERR LIMIT";
  }
  store.add(new Event(eid, src, pair.sev, pair.conf));
  return `OK ${eid}`;
}

function doDel(store, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  if (store.get(parts[1]) === undefined) {
    return "ERR NOENT";
  }
  history.snapshot(store);
  store.remove(parts[1]);
  return `OK ${parts[1]}`;
}

function doUpdate(store, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const ev = store.get(parts[1]);
  if (ev === undefined) {
    return "ERR NOENT";
  }
  const pair = parser.parseSevConf(parts[2], parts[3]);
  if (pair === null) {
    return "ERR ARG";
  }
  history.snapshot(store);
  ev.sev = pair.sev;
  ev.conf = pair.conf;
  ev.bump();
  return `OK ${ev.eid}`;
}

function doTag(store, parts) {
  if (parts.length !== 3) {
    return "ERR SYNTAX";
  }
  const ev = store.get(parts[1]);
  if (ev === undefined) {
    return "ERR NOENT";
  }
  const tag = parts[2];
  if (!parser.validTag(tag)) {
    return "ERR ARG";
  }
  if (!ev.tags.includes(tag)) {
    ev.tags.push(tag);
  }
  return `OK tags=${ev.tags.length}`;
}

function doBatch(store, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const mode = parts[1];
  const src = parts[2];
  if (mode !== "rise" && mode !== "fall") {
    return "ERR ARG";
  }
  const k = parser.parseInteger(parts[3]);
  if (k === null || k <= 0) {
    return "ERR ARG";
  }
  if (!parser.validId(src)) {
    return "ERR ARG";
  }
  history.snapshot(store);
  let changed = 0;
  for (const ev of query.bySource(query.collect(store), src)) {
    let conf = mode === "rise" ? ev.conf + k : ev.conf - k;
    if (conf < 0) {
      conf = 0;
    }
    if (conf > 100) {
      conf = 100;
    }
    if (conf !== ev.conf) {
      ev.conf = conf;
    }
    ev.bump();
    changed += 1;
  }
  return `OK ${changed}`;
}

module.exports = { doAdd, doDel, doUpdate, doTag, doBatch };
