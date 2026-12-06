"use strict";

const { parseCategory, parseInteger } = require("./parser");

function select(store, cat, lo, hi) {
  const chosen = [];
  const ids = store.idsSorted();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    if (cat !== null && rec.cat !== cat) {
      continue;
    }
    if (rec.level < lo) {
      continue;
    }
    if (rec.level > hi) {
      continue;
    }
    chosen.push(rec);
  }
  return chosen;
}

function doList(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const catTok = args[0];
  let cat = null;
  if (catTok !== "*") {
    cat = parseCategory(catTok);
    if (cat === null) {
      return ["ERR CAT"];
    }
  }
  const lo = parseInteger(args[1]);
  if (lo === null) {
    return ["ERR ARG"];
  }
  const hi = parseInteger(args[2]);
  if (hi === null) {
    return ["ERR ARG"];
  }
  const chosen = select(store, cat, lo, hi);
  const out = ["CNT " + chosen.length];
  let index = 0;
  while (index < chosen.length) {
    out.push(chosen[index].line());
    index += 1;
  }
  return out;
}

function countInRange(store, lo, hi) {
  let total = 0;
  const ids = store.idsSorted();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    if (rec.level >= lo && rec.level <= hi) {
      total += 1;
    }
  }
  return total;
}

module.exports = { select, doList, countInRange };
