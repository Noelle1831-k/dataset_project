"use strict";

const parser = require("./parser");
const storeLib = require("./store");

function cmdAdd(store, hist, args) {
  if (args.length !== 5) {
    return parser.err("ARGS");
  }
  const record = parser.parseClipRecord(args);
  if (typeof record === "string") {
    return parser.err(record);
  }
  if (store.has(record.id)) {
    return parser.err("DUP");
  }
  hist.push(store.snapshot(), "ADD", record.id);
  const pos = store.add(storeLib.makeClip(record.id, record.src, record.dur, record.tier, record.trans));
  return "OK " + record.id + " " + pos;
}

function cmdImport(store, hist, args) {
  if (args.length < 1) {
    return parser.err("ARGS");
  }
  const count = parser.parseUint(args[0], 0, 1000);
  if (count === null) {
    return parser.err("NUM");
  }
  const body = args.slice(1);
  if (body.length !== count * 5) {
    return parser.err("ARGS");
  }
  const pending = [];
  const seen = {};
  for (let i = 0; i < count; i += 1) {
    const off = i * 5;
    const record = parser.parseClipRecord(body.slice(off, off + 5));
    if (typeof record === "string") {
      return parser.err(record);
    }
    if (store.has(record.id) || seen[record.id] === true) {
      return parser.err("DUP");
    }
    seen[record.id] = true;
    pending.push(record);
  }
  hist.push(store.snapshot(), "IMPORT", String(count));
  let total = 0;
  for (let i = 0; i < pending.length; i += 1) {
    const record = pending[i];
    store.add(storeLib.makeClip(record.id, record.src, record.dur, record.tier, record.trans));
    total += record.dur;
  }
  return "OK " + count + " " + total;
}

function cmdSet(store, hist, args) {
  if (args.length !== 3) {
    return parser.err("ARGS");
  }
  const cid = args[0];
  const field = args[1];
  const raw = args[2];
  if (!parser.isIdent(cid)) {
    return parser.err("NUM");
  }
  if (!store.has(cid)) {
    return parser.err("NOTFOUND");
  }
  let value = null;
  if (field === "dur") {
    value = parser.parseDur(raw);
  } else if (field === "tier") {
    value = parser.parseTier(raw);
  } else if (field === "trans") {
    value = parser.parseTrans(raw);
  } else {
    return parser.err("DOMAIN");
  }
  if (value === null) {
    return parser.err("NUM");
  }
  hist.push(store.snapshot(), "SET", cid);
  store.get(cid)[field] = value;
  store.version += 1;
  return "OK " + cid + " " + field + " " + value;
}

function cmdDel(store, hist, args) {
  if (args.length !== 1) {
    return parser.err("ARGS");
  }
  const cid = args[0];
  if (!store.has(cid)) {
    return parser.err("NOTFOUND");
  }
  hist.push(store.snapshot(), "DEL", cid);
  store.remove(cid);
  return "OK " + cid;
}

function cmdMove(store, hist, args) {
  if (args.length !== 2) {
    return parser.err("ARGS");
  }
  const cid = args[0];
  const pos = parser.parseUint(args[1], 0, 100000);
  if (pos === null) {
    return parser.err("NUM");
  }
  if (!store.has(cid)) {
    return parser.err("NOTFOUND");
  }
  if (store.size() === 0 || pos >= store.size()) {
    return parser.err("DOMAIN");
  }
  hist.push(store.snapshot(), "MOVE", cid);
  const result = store.move(cid, pos);
  if (result < 0) {
    return parser.err("DOMAIN");
  }
  return "OK " + cid + " " + pos;
}

function scaledBase(store, cid) {
  const clip = store.get(cid);
  if (clip === null) {
    return 0;
  }
  return storeLib.baseOf(clip);
}

module.exports = { cmdAdd, cmdImport, cmdSet, cmdDel, cmdMove, scaledBase };
