"use strict";

const { isWord, parseFilter } = require("./parser");
const { charScore, charPower } = require("./analytics");

function cmdGet(store, args, out) {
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
  let row = "CHAR " + ch.cid + " " + ch.name + " " + ch.race + " " + ch.klass;
  row += " " + ch.level + " " + ch.str + " " + ch.dex + " " + ch.int;
  row += " " + ch.vit + " " + charScore(ch) + " " + charPower(ch);
  row += " " + ch.equipCount() + " " + store.points;
  out.push(row);
  return true;
}

function match(ch, race, klass) {
  if (race !== "" && ch.race !== race) {
    return false;
  }
  if (klass !== "" && ch.klass !== klass) {
    return false;
  }
  return true;
}

function cmdList(store, args, out) {
  const filters = parseFilter(args);
  if (filters === null) {
    out.push("ERR ARGS");
    return false;
  }
  const race = filters[0];
  const klass = filters[1];
  const rows = [];
  for (const ch of store.scan()) {
    if (!match(ch, race, klass)) {
      continue;
    }
    rows.push("ROW " + ch.cid + " " + charScore(ch) + " " + charPower(ch)
      + " " + ch.level);
  }
  out.push("LIST " + rows.length);
  for (const row of rows) {
    out.push(row);
  }
  return true;
}

function findByName(store, name) {
  const hits = [];
  for (const ch of store.scan()) {
    if (ch.name === name) {
      hits.push(ch);
    }
  }
  return hits;
}

module.exports = { cmdGet, match, cmdList, findByName };
