"use strict";

const { parseCreate, isWord, isInt, toInt, inRange, ATTRS } = require("./parser");
const { Character } = require("./store");

function cmdInit(store, hist, args, out) {
  if (args.length !== 1 || !isInt(args[0])) {
    out.push("ERR INIT");
    return false;
  }
  const budget = toInt(args[0]);
  if (!inRange(budget, 1, 100000)) {
    out.push("ERR INIT");
    return false;
  }
  store.reset(budget);
  hist.clear();
  out.push("OK INIT " + budget);
  return true;
}

function cmdCreate(store, hist, args, out) {
  const parsed = parseCreate(args);
  if (parsed === null) {
    out.push("ERR ARGS");
    return false;
  }
  const cid = parsed[0];
  if (store.lookup(cid) !== null) {
    out.push("ERR DUPLICATE");
    return false;
  }
  const ch = new Character(parsed[0], parsed[1], parsed[2], parsed[3]);
  store.add(ch);
  hist.push(["CREATE", cid, null]);
  out.push("OK CREATE " + cid);
  return true;
}

function cmdSet(store, hist, args, out) {
  if (args.length !== 3) {
    out.push("ERR ARGS");
    return false;
  }
  const cid = args[0];
  const attr = args[1];
  const raw = args[2];
  if (!isWord(cid, 16)) {
    out.push("ERR ARGS");
    return false;
  }
  if (ATTRS.indexOf(attr) < 0) {
    out.push("ERR VALUE");
    return false;
  }
  if (!isInt(raw)) {
    out.push("ERR VALUE");
    return false;
  }
  const value = toInt(raw);
  if (!inRange(value, 1, 999)) {
    out.push("ERR VALUE");
    return false;
  }
  const ch = store.lookup(cid);
  if (ch === null) {
    out.push("ERR NOTFOUND");
    return false;
  }
  const prev = ch[attr];
  if (prev === value) {
    out.push("OK SET " + cid + " " + attr + " " + value);
    return true;
  }
  ch[attr] = value;
  hist.push(["SET", cid, [attr, prev]]);
  out.push("OK SET " + cid + " " + attr + " " + value);
  return true;
}

function cmdEquip(store, hist, args, out) {
  if (args.length !== 2) {
    out.push("ERR ARGS");
    return false;
  }
  const cid = args[0];
  const item = args[1];
  if (!isWord(cid, 16) || !isWord(item, 12)) {
    out.push("ERR ARGS");
    return false;
  }
  const ch = store.lookup(cid);
  if (ch === null) {
    out.push("ERR NOTFOUND");
    return false;
  }
  if (ch.equipped.length >= 4) {
    out.push("ERR FULL");
    return false;
  }
  for (let i = 0; i < ch.equipped.length; i += 1) {
    if (ch.equipped[i] === item) {
      out.push("ERR DUPLICATE");
      return false;
    }
  }
  ch.equipped.push(item);
  hist.push(["EQUIP", cid, item]);
  out.push("OK EQUIP " + cid + " " + item);
  return true;
}

function cmdLevelup(store, hist, args, out) {
  if (args.length !== 2) {
    out.push("ERR ARGS");
    return false;
  }
  const cid = args[0];
  const raw = args[1];
  if (!isWord(cid, 16) || !isInt(raw)) {
    out.push("ERR ARGS");
    return false;
  }
  const n = toInt(raw);
  if (!inRange(n, 1, 20)) {
    out.push("ERR RANGE");
    return false;
  }
  const ch = store.lookup(cid);
  if (ch === null) {
    out.push("ERR NOTFOUND");
    return false;
  }
  const cost = n * 3;
  if (cost > store.points) {
    out.push("ERR POINTS");
    return false;
  }
  ch.level = ch.level + n;
  store.points = store.points - cost;
  hist.push(["LEVELUP", cid, n]);
  out.push("OK LEVELUP " + cid + " " + ch.level + " " + store.points);
  return true;
}

function cmdDel(store, hist, args, out) {
  if (args.length !== 1) {
    out.push("ERR ARGS");
    return false;
  }
  const cid = args[0];
  if (!isWord(cid, 16)) {
    out.push("ERR ARGS");
    return false;
  }
  const ch = store.lookup(cid);
  if (ch === null) {
    out.push("ERR NOTFOUND");
    return false;
  }
  const pos = store.index.get(cid);
  if (pos === undefined) {
    out.push("ERR NOTFOUND");
    return false;
  }
  const snap = ch.snapshot();
  store.remove(cid);
  hist.push(["DEL", cid, [pos, snap]]);
  out.push("OK DEL " + cid);
  return true;
}

module.exports = { cmdInit, cmdCreate, cmdSet, cmdEquip, cmdLevelup, cmdDel };
