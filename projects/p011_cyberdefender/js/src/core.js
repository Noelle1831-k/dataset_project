"use strict";

const { isId, isTag, parseIntStrict } = require("./parser");
const { riskScore, srcCounts, ranked, levelOf, aggregate, applyBatch } = require("./algo");

const HISTORY_CAP = 32;
const EVENT_LIMIT = 400;
const COUNT_CAP = 9;

class Event {
  constructor(eid, src, sev, conf) {
    this.eid = eid;
    this.src = src;
    this.sev = sev;
    this.conf = conf;
    this.count = 1;
    this.tags = [];
  }

  copy() {
    const clone = new Event(this.eid, this.src, this.sev, this.conf);
    clone.count = this.count;
    clone.tags = this.tags.slice();
    return clone;
  }

  bump() {
    if (this.count < COUNT_CAP) {
      this.count += 1;
    }
    return this.count;
  }
}

function fmt(x) {
  let v = x;
  if (Math.abs(v) < 1e-9) {
    v = 0.0;
  }
  return v.toFixed(2);
}

class Store {
  constructor() {
    this.events = {};
    this.order = [];
    this.history = [];
  }

  get(eid) {
    const ev = this.events[eid];
    return ev === undefined ? null : ev;
  }

  add(ev) {
    this.events[ev.eid] = ev;
    this.order.push(ev.eid);
  }

  remove(eid) {
    delete this.events[eid];
    const idx = this.order.indexOf(eid);
    if (idx >= 0) {
      this.order.splice(idx, 1);
    }
  }

  total() {
    return this.order.length;
  }

  all() {
    return this.order.map((id) => this.events[id]);
  }

  snapshot() {
    const state = {};
    const ids = [];
    for (const eid of this.order) {
      state[eid] = this.events[eid].copy();
      ids.push(eid);
    }
    if (this.history.length >= HISTORY_CAP) {
      this.history.shift();
    }
    this.history.push({ state: state, ids: ids });
  }

  restore() {
    if (this.history.length === 0) {
      return null;
    }
    const snap = this.history.pop();
    this.events = snap.state;
    this.order = snap.ids;
    return this.order.length;
  }
}

function validRange(sv, cf) {
  return sv >= 1 && sv <= 5 && cf >= 0 && cf <= 100;
}

function execute(store, line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  const cmd = parts[0];
  if (cmd === "ADD") {
    return cmdAdd(store, parts);
  }
  if (cmd === "DEL") {
    return cmdDel(store, parts);
  }
  if (cmd === "UPDATE") {
    return cmdUpdate(store, parts);
  }
  if (cmd === "TAG") {
    return cmdTag(store, parts);
  }
  if (cmd === "RANK") {
    return cmdRank(store, parts);
  }
  if (cmd === "SCORE") {
    return cmdScore(store, parts);
  }
  if (cmd === "BATCH") {
    return cmdBatch(store, parts);
  }
  if (cmd === "UNDO") {
    if (parts.length !== 1) {
      return "ERR SYNTAX";
    }
    const n = store.restore();
    if (n === null) {
      return "ERR EMPTY";
    }
    return "OK " + n;
  }
  if (cmd === "STATS") {
    if (parts.length !== 1) {
      return "ERR SYNTAX";
    }
    const agg = aggregate(store.all());
    return "STATS n=" + agg.n + " avg=" + fmt(agg.avg) + " max=" + fmt(agg.max) + " min=" + fmt(agg.min) + " src=" + agg.src;
  }
  return "ERR SYNTAX";
}

function cmdAdd(store, parts) {
  if (parts.length !== 5) {
    return "ERR SYNTAX";
  }
  const eid = parts[1];
  const src = parts[2];
  if (!isId(eid) || !isId(src)) {
    return "ERR ARG";
  }
  const sv = parseIntStrict(parts[3]);
  const cf = parseIntStrict(parts[4]);
  if (sv === null || cf === null) {
    return "ERR ARG";
  }
  if (!validRange(sv, cf)) {
    return "ERR ARG";
  }
  if (store.get(eid) !== null) {
    return "ERR EXISTS";
  }
  if (store.total() >= EVENT_LIMIT) {
    return "ERR LIMIT";
  }
  store.add(new Event(eid, src, sv, cf));
  return "OK " + eid;
}

function cmdDel(store, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const eid = parts[1];
  if (store.get(eid) === null) {
    return "ERR NOENT";
  }
  store.snapshot();
  store.remove(eid);
  return "OK " + eid;
}

function cmdUpdate(store, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const ev = store.get(parts[1]);
  if (ev === null) {
    return "ERR NOENT";
  }
  const sv = parseIntStrict(parts[2]);
  const cf = parseIntStrict(parts[3]);
  if (sv === null || cf === null) {
    return "ERR ARG";
  }
  if (sv < 1 || sv > 5 || cf < 0 || cf > 100) {
    return "ERR ARG";
  }
  store.snapshot();
  ev.sev = sv;
  ev.conf = cf;
  ev.bump();
  return "OK " + ev.eid;
}

function cmdTag(store, parts) {
  if (parts.length !== 3) {
    return "ERR SYNTAX";
  }
  const ev = store.get(parts[1]);
  if (ev === null) {
    return "ERR NOENT";
  }
  const tag = parts[2];
  if (!isTag(tag)) {
    return "ERR ARG";
  }
  if (ev.tags.indexOf(tag) < 0) {
    ev.tags.push(tag);
  }
  return "OK tags=" + ev.tags.length;
}

function cmdRank(store, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const ms = parseIntStrict(parts[1]);
  if (ms === null || ms < 1 || ms > 5) {
    return "ERR ARG";
  }
  const rows = ranked(store.all(), ms);
  const out = ["RANK " + ms + " " + rows.length];
  for (const row of rows) {
    out.push(row.id + ":" + fmt(row.score));
  }
  return out.join("\n");
}

function cmdScore(store, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const ev = store.get(parts[1]);
  if (ev === null) {
    return "ERR NOENT";
  }
  const counts = srcCounts(store.all());
  const sc = riskScore(ev, counts);
  return "SCORE " + ev.eid + " " + fmt(sc) + " " + levelOf(sc);
}

function cmdBatch(store, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const mode = parts[1];
  const k = parseIntStrict(parts[3]);
  if (mode !== "rise" && mode !== "fall") {
    return "ERR ARG";
  }
  if (k === null || k <= 0) {
    return "ERR ARG";
  }
  if (!isId(parts[2])) {
    return "ERR ARG";
  }
  store.snapshot();
  const n = applyBatch(store.all(), mode, parts[2], k);
  return "OK " + n;
}

module.exports = { Store, Event, execute, fmt };
