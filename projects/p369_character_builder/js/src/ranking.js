"use strict";

const { isInt, toInt, inRange } = require("./parser");
const { charScore } = require("./analytics");

function rankKey(ch) {
  return [-charScore(ch), -ch.level, ch.cid];
}

function cmpKeys(a, b) {
  for (let i = 0; i < a.length; i += 1) {
    if (a[i] < b[i]) {
      return -1;
    }
    if (a[i] > b[i]) {
      return 1;
    }
  }
  return 0;
}

function order(store) {
  const pool = [];
  for (const ch of store.scan()) {
    pool.push(ch);
  }
  pool.sort((a, b) => cmpKeys(rankKey(a), rankKey(b)));
  return pool;
}

function cmpChars(a, b) {
  const sa = charScore(a);
  const sb = charScore(b);
  if (sa !== sb) {
    if (sa > sb) {
      return -1;
    }
    return 1;
  }
  if (a.level !== b.level) {
    if (a.level > b.level) {
      return -1;
    }
    return 1;
  }
  if (a.cid < b.cid) {
    return -1;
    }
  if (a.cid > b.cid) {
    return 1;
  }
  return 0;
}

function topK(store, k) {
  const ordered = order(store);
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const picked = [];
  let i = 0;
  while (i < limit) {
    picked.push(ordered[i]);
    i += 1;
  }
  return picked;
}

function cmdTop(store, args, out) {
  if (args.length !== 1 || !isInt(args[0])) {
    out.push("ERR ARGS");
    return false;
  }
  const k = toInt(args[0]);
  if (!inRange(k, 1, 100)) {
    out.push("ERR RANGE");
    return false;
  }
  const picked = topK(store, k);
  out.push("TOP " + picked.length);
  for (let i = 0; i < picked.length; i += 1) {
    const ch = picked[i];
    out.push("TRANK " + (i + 1) + " " + ch.cid + " " + charScore(ch));
  }
  return true;
}

module.exports = { rankKey, cmpKeys, order, cmpChars, topK, cmdTop };
